"""
Sistema de Controle de Acesso - Frontend Streamlit

Interface web administrativa para gerenciamento do sistema de controle de acesso físico.
Implementa comunicação MQTT, integração com Supabase e criptografia pós-quântica.

Autor: TiConecta - Grupo TicTac
Data: Dezembro 2024
"""

import streamlit as st
import time
import json
import os
import base64
import ctypes
import paho.mqtt.client as mqtt
import pandas as pd
from datetime import datetime, timedelta
from supabase import create_client, Client
import pytz
import uuid

# ============================================================
#           CONSTANTES DE CONFIGURAÇÃO
# ============================================================

# Configurações da aplicação
APP_TITLE = "TiConnecta Admin"
APP_ICON = "🚈"
APP_LAYOUT = "wide"

# Configurações MQTT
MQTT_BROKER = "broker.hivemq.com"
MQTT_PORT = 1883
MQTT_CLIENT_ID = "PQC_Cloud_Admin_Client"
MQTT_TOPIC_PREFIX = "sistema"
MQTT_TOPIC_SUFFIX_LOG = "log"
MQTT_TOPIC_SUFFIX_CMD = "comando"

# Configurações de dispositivos conhecidos
KNOWN_DOORS = ["door_01", "door_02"]

# Configurações de arquivos
KEY_FILE = "dilithium_secret.key"
DLL_FILE = "dilithium.dll"
LOGO_FILE = "logo.png"

# Configurações de criptografia
CRYPTO_SECRETKEYBYTES = 2560
CRYPTO_BYTES = 2420

# Configurações de timeout e delays
TX_TIMEOUT_SECONDS = 5
TX_SUCCESS_DELAY_SECONDS = 1.5
TX_FORCE_DELAY_SECONDS = 2
FRAGMENT_UPDATE_INTERVAL_SEC = 2
HEARTBEAT_TIMEOUT_SEC = 65
SYNC_DELAY_SEC = 0.2

# Configurações de interface
MAX_LOG_BUFFER_SIZE = 500
DEFAULT_HOURS_BACK = 24
MAX_LOGS_FETCH = 1000

# Configurações de timezone
TIMEZONE_SP = 'America/Sao_Paulo'

# Mapeamento de ações para exibição
ACTION_MAP = {
    "MQTT_PQC": "OPEN_REMOTE",
    "RFID_PASS": "OPEN_TAG",
    "TOTP": "OPEN_TOTP",
    "ERR": "DENIED",
    "PING": "PING_RESPONSE",
    "HEARTBEAT": "HEARTBEAT",
    "OPEN_REMOTE": "OPEN_REMOTE",
    "OPEN_TAG": "OPEN_TAG",
    "OPEN_TOTP": "OPEN_TOTP",
    "DENIED": "DENIED",
    "PING_RESPONSE": "PING_RESPONSE",
    "ADD": "ADD",
    "DEL": "DEL",
    "DB_RESET": "DB_RESET"
}

# Opções de navegação
NAV_OPTIONS = ["📡 Monitor (Logs)", "👥 Usuários", "🛠️ Sistema"]

# Opções de filtro
FILTER_ALL_DOORS = "Todos (*)"
FILTER_ALL_ACTIONS = "Todos (*)"
POSSIBLE_ACTIONS = ["OPEN_REMOTE", "OPEN_TAG", "OPEN_TOTP", "DENIED", 
                    "PING_RESPONSE", "ADD", "DEL", "DB_RESET"]

# Configurações de página
st.set_page_config(page_title=APP_TITLE, page_icon=APP_ICON, layout=APP_LAYOUT)

st.markdown("""
    <style>
    .stRadio > div[role="radiogroup"] > label > div:first-child {
        background-color: #FF5722 !important;
        border-color: #FF5722 !important;
    }

    div[data-baseweb="radio"] input[type="radio"]:checked {
        accent-color: #FF5722 !important;
        filter: hue-rotate(140deg);
    }

    div[role="radiogroup"] label[data-baseweb="radio"] > div:first-child {
        background-color: #FF5722 !important;
        border-color: #FF5722 !important;
    }
    
    .stAlert {
        border-radius: 8px;
    }
    </style>
""", unsafe_allow_html=True)

# ============================================================
#           INICIALIZAÇÃO DE SERVIÇOS
# ============================================================

def get_supabase_config():
    """
    Obtém configurações do Supabase a partir dos secrets do Streamlit.
    @return Tupla (url, key) ou (None, None) se não configurado
    """
    if "supabase" in st.secrets:
        return st.secrets["supabase"]["url"], st.secrets["supabase"]["key"]
    return None, None

@st.cache_resource
def init_supabase():
    """
    Inicializa cliente Supabase com tratamento de erros.
    @return Cliente Supabase ou None em caso de erro
    """
    try:
        url, key = get_supabase_config()
        if url and key:
            return create_client(url, key)
        return None
    except Exception as e:
        print(f"[ERRO] Falha ao inicializar Supabase: {e}")
        return None

db_client = init_supabase()

# ============================================================
#           1. MOTOR CRIPTOGRÁFICO
# ============================================================

class DilithiumLib:
    """
    Wrapper para biblioteca Dilithium via ctypes.
    Encapsula operações de assinatura digital pós-quântica.
    """
    
    def __init__(self, dll_path):
        """
        Inicializa biblioteca Dilithium.
        @param dll_path: Caminho para arquivo DLL/SO
        @raises FileNotFoundError: Se DLL não encontrada
        """
        if not os.path.exists(dll_path):
            raise FileNotFoundError(f"Biblioteca Dilithium não encontrada: {dll_path}")
        
        try:
            self.lib = ctypes.CDLL(os.path.abspath(dll_path))
            self.lib.pqcrystals_dilithium2_ref_signature.argtypes = [
                ctypes.POINTER(ctypes.c_ubyte), 
                ctypes.POINTER(ctypes.c_size_t),
                ctypes.POINTER(ctypes.c_ubyte), 
                ctypes.c_size_t,
                ctypes.c_void_p, 
                ctypes.c_size_t, 
                ctypes.POINTER(ctypes.c_ubyte)
            ]
        except Exception as e:
            raise RuntimeError(f"Falha ao carregar biblioteca Dilithium: {e}")

@st.cache_resource
def get_signer():
    """
    Obtém instância do assinador criptográfico.
    @return Instância de CryptoSigner
    """
    class CryptoSigner:
        """
        Assinador criptográfico usando Dilithium2.
        Encapsula operações de assinatura digital.
        """
        
        def __init__(self, key_path, dll_path):
            """
            Inicializa assinador com chave secreta.
            @param key_path: Caminho para arquivo de chave secreta
            @param dll_path: Caminho para biblioteca Dilithium
            """
            self.sk = None
            try:
                self.pqc_lib = DilithiumLib(dll_path)
                if os.path.exists(key_path):
                    with open(key_path, "rb") as f:
                        self.sk = f.read()
                else:
                    print(f"[AVISO] Arquivo de chave não encontrado: {key_path}")
            except FileNotFoundError as e:
                print(f"[ERRO] {e}")
            except Exception as e:
                print(f"[ERRO] Falha ao inicializar assinador: {e}")
        
        def sign(self, message_str):
            """
            Assina mensagem com chave secreta Dilithium.
            @param message_str: Mensagem a assinar (string)
            @return Assinatura em Base64 ou string vazia em caso de erro
            """
            if not self.sk:
                return ""
            
            try:
                msg_bytes = message_str.encode('utf-8')
                sig_buffer = (ctypes.c_ubyte * CRYPTO_BYTES)()
                sig_len_ptr = ctypes.c_size_t(0)
                m_ptr = (ctypes.c_ubyte * len(msg_bytes)).from_buffer_copy(msg_bytes)
                sk_ptr = (ctypes.c_ubyte * CRYPTO_SECRETKEYBYTES).from_buffer_copy(self.sk)
                
                res = self.pqc_lib.lib.pqcrystals_dilithium2_ref_signature(
                    sig_buffer, ctypes.byref(sig_len_ptr), m_ptr, len(msg_bytes), 
                    None, 0, sk_ptr
                )
                
                if res == 0:
                    return base64.b64encode(bytes(sig_buffer)).decode('utf-8')
                else:
                    print(f"[ERRO] Falha na assinatura: código {res}")
                    return ""
            except Exception as e:
                print(f"[ERRO] Exceção ao assinar: {e}")
                return ""
    
    return CryptoSigner(KEY_FILE, DLL_FILE)

signer = get_signer()

# ============================================================
#           2. ESTADO E DADOS
# ============================================================

@st.cache_resource
def get_shared_state():
    initial_heartbeats = {door: 0 for door in KNOWN_DOORS}
    return {
        "buffer": [],
        "heartbeats": initial_heartbeats,
        "mqtt_connected_at": time.time(),
        "mqtt_status": "Desconectado"
    }

shared_state = get_shared_state()

if "tx_status" not in st.session_state:
    st.session_state.tx_status = "IDLE"
    st.session_state.tx_cmd = ""
    st.session_state.tx_data = {}
    st.session_state.tx_target = ""
    st.session_state.tx_start_time = 0

def reset_tx():
    st.session_state.tx_status = "IDLE"
    st.session_state.tx_cmd = ""
    st.session_state.tx_data = {}
    st.session_state.tx_target = ""
    st.session_state.tx_start_time = 0

def start_tx(target, cmd, data):
    st.session_state.tx_status = "WAITING"
    st.session_state.tx_target = target
    st.session_state.tx_cmd = cmd
    st.session_state.tx_data = data
    st.session_state.tx_start_time = time.time()
    # Enviar comando inicial
    send_signed_command(target, cmd, data)

def get_logs_from_supabase(hours_back=DEFAULT_HOURS_BACK):
    """
    Obtém logs de acesso do Supabase.
    @param hours_back: Número de horas para buscar no passado
    @return Lista de logs formatados ou lista vazia em caso de erro
    """
    if not db_client: 
        return []
    
    try:
        limit_utc = datetime.now(pytz.utc) - timedelta(hours=hours_back)
        limit_utc_iso = limit_utc.isoformat()
        
        res = db_client.table("access_logs") \
            .select("*") \
            .gte("timestamp", limit_utc_iso) \
            .order("timestamp", desc=True) \
            .limit(MAX_LOGS_FETCH) \
            .execute()
        
        cleaned = []
        tz_sp = pytz.timezone(TIMEZONE_SP)

        if res.data:
            for item in res.data:
                try:
                    ts_raw = item.get("timestamp", "")
                    dt_obj = pd.to_datetime(ts_raw, utc=True)
                    dt_sp = dt_obj.tz_convert(tz_sp)
                    ts_str = dt_sp.strftime("%d/%m %H:%M:%S")
                except Exception as e: 
                    print(f"[ERRO] Falha ao processar timestamp: {e}")
                    ts_str = item.get("timestamp", "?")

                raw_act = item.get("action", "UNKNOWN")
                act = ACTION_MAP.get(raw_act, raw_act)
                
                # Ignora heartbeats na visualização
                if act == "HEARTBEAT": 
                    continue

                cleaned.append({
                    "time": ts_str,
                    "dev": item.get("dev", "?"),
                    "action": act,
                    "user": item.get("user_uid", "-"),
                    "status": item.get("status", ""),
                    "details": item.get("details", "")
                })
        return cleaned
    except Exception as e:
        print(f"[ERRO] Falha ao buscar logs do Supabase: {e}")
        return []

if "initial_load_done" not in st.session_state:
    with st.spinner('Conectando ao banco de dados e baixando logs recentes...'):
        recent_logs = get_logs_from_supabase(hours_back=24)
        shared_state["buffer"] = recent_logs
        st.session_state["initial_load_done"] = True
    if recent_logs: st.toast(f"{len(recent_logs)} logs carregados."); time.sleep(0.5); st.rerun()

def save_log_cloud(log_entry):
    """
    Salva log de acesso no Supabase.
    @param log_entry: Dicionário com dados do log
    """
    if not db_client: 
        return
    
    try:
        # Ignora heartbeats
        if log_entry.get("action") == "HEARTBEAT":
            return
        
        ts_now_utc = datetime.now(pytz.utc).isoformat()
        db_client.table("access_logs").insert({
            "timestamp": ts_now_utc,
            "dev": log_entry.get("dev", "?"),
            "action": log_entry.get("action", "UNKNOWN"),
            "user_uid": log_entry.get("user", "-"),
            "status": log_entry.get("status", ""),
            "details": log_entry.get("details", "")
        }).execute()
    except Exception as e:
        print(f"[ERRO] Falha ao salvar log no Supabase: {e}")

# ============================================================
#           3. MQTT
# ============================================================

def on_connect(client, userdata, flags, rc, properties=None):
    """
    Callback de conexão MQTT.
    @param client: Cliente MQTT
    @param userdata: Dados do usuário
    @param flags: Flags de conexão
    @param rc: Código de resultado (0 = sucesso)
    @param properties: Propriedades (MQTT v5)
    """
    if rc == 0:
        shared_state["mqtt_status"] = "Conectado"
        shared_state["mqtt_connected_at"] = time.time()
        for door in KNOWN_DOORS: 
            topic = f"{MQTT_TOPIC_PREFIX}/{door}/{MQTT_TOPIC_SUFFIX_LOG}"
            try:
                client.subscribe(topic)
                print(f"[INFO] Inscrito no tópico: {topic}")
            except Exception as e:
                print(f"[ERRO] Falha ao inscrever em {topic}: {e}")
    else:
        shared_state["mqtt_status"] = f"Erro {rc}"
        print(f"[ERRO] Falha ao conectar MQTT: código {rc}")

def on_message(client, userdata, msg):
    """
    Callback de mensagem MQTT recebida.
    @param client: Cliente MQTT
    @param userdata: Dados do usuário
    @param msg: Mensagem recebida
    """
    try:
        payload_str = msg.payload.decode('utf-8')
        topic_parts = msg.topic.split('/')
        
        if len(topic_parts) < 2:
            print(f"[ERRO] Tópico inválido: {msg.topic}")
            return
        
        dev_raw = topic_parts[1]
        dev = dev_raw.lower()
        
        tz_sp = pytz.timezone(TIMEZONE_SP)
        timestamp = datetime.now(tz_sp).strftime("%H:%M:%S")
        
        try:
            data = json.loads(payload_str)
            raw_act = data.get("m", "UNKNOWN")
            action = ACTION_MAP.get(raw_act, raw_act)
            user = data.get("u", "-")
            status = data.get("s", "INFO")
            extra = str(data.get("r", ""))
            
            # Adiciona informações de sistema se disponíveis
            if not extra and "rssi" in data:
                extra = f"RSSI: {data['rssi']} | Heap: {data.get('heap','?')}"

            log_entry = {
                "time": timestamp, 
                "dev": dev, 
                "action": action,
                "user": user, 
                "status": status, 
                "details": extra,
                "raw_ts": time.time()
            }
        except json.JSONDecodeError as e:
            print(f"[ERRO] Falha ao decodificar JSON: {e}")
            log_entry = {
                "time": timestamp, 
                "dev": dev, 
                "action": "RAW", 
                "user": "?", 
                "status": "?", 
                "details": payload_str, 
                "raw_ts": time.time()
            }
        
        # Processa heartbeat separadamente
        if log_entry["action"] == "HEARTBEAT":
            shared_state["heartbeats"][dev] = time.time()
        else:
            shared_state["buffer"].insert(0, log_entry)
            # Limita tamanho do buffer
            if len(shared_state["buffer"]) > MAX_LOG_BUFFER_SIZE:
                shared_state["buffer"].pop()
            save_log_cloud(log_entry)
            
    except Exception as e: 
        print(f"[ERRO] Exceção no callback MQTT: {e}")

@st.cache_resource
def start_mqtt():
    """
    Inicializa e conecta cliente MQTT.
    @return Cliente MQTT conectado ou None em caso de erro
    """
    try:
        client_id = f"PQC_Admin_{uuid.uuid4()}"
        client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id)
        client.on_connect = on_connect
        client.on_message = on_message
        client.connect(MQTT_BROKER, MQTT_PORT)
        client.loop_start()
        print(f"[INFO] Cliente MQTT iniciado: {MQTT_BROKER}:{MQTT_PORT}")
        return client
    except Exception as e:
        print(f"[ERRO] Falha ao iniciar MQTT: {e}")
        return None

mqtt_client = start_mqtt()

def send_signed_command(targets, cmd, data=None):
    """
    Envia comando assinado via MQTT para dispositivo(s).
    @param targets: String ou lista de IDs de dispositivos ("*" para todos)
    @param cmd: Comando a executar
    @param data: Dados adicionais do comando (opcional)
    @return True se enviado com sucesso, False caso contrário
    """
    # Normaliza targets para lista
    if isinstance(targets, str): 
        if "," in targets:
            targets = [t.strip().lower() for t in targets.split(",")]
        else:
            targets = [targets.lower()]
    
    # Determina dispositivos finais
    final_targets = []
    if "*" in targets:
        final_targets = KNOWN_DOORS
    else:
        final_targets = [t for t in targets if t in KNOWN_DOORS]
    
    if not final_targets:
        print(f"[ERRO] Nenhum dispositivo válido: {targets}")
        return False

    # Prepara payload
    ts_agora = int(time.time())
    payload = {"cmd": cmd, "ts": ts_agora}
    if data:
        payload.update(data)
    
    # Assina mensagem
    msg_orig = f"{payload['cmd']}|{payload['ts']}"
    signature = signer.sign(msg_orig)
    
    if not signature:
        print("[ERRO] Falha ao gerar assinatura")
        return False
    
    if not mqtt_client:
        print("[ERRO] Cliente MQTT não disponível")
        return False
    
    # Adiciona assinatura e envia
    payload["sig"] = signature
    payload_json = json.dumps(payload)
    
    success_count = 0
    for door in final_targets:
        topic = f"{MQTT_TOPIC_PREFIX}/{door}/{MQTT_TOPIC_SUFFIX_CMD}"
        try:
            result = mqtt_client.publish(topic, payload_json)
            if result.rc == mqtt.MQTT_ERR_SUCCESS:
                success_count += 1
                print(f"[INFO] Comando enviado para {door}: {cmd}")
            else:
                print(f"[ERRO] Falha ao publicar em {topic}: código {result.rc}")
        except Exception as e:
            print(f"[ERRO] Exceção ao enviar comando para {door}: {e}")
    
    return success_count > 0

# ============================================================
#           4. FUNÇÕES DE SUPORTE
# ============================================================

def get_all_users():
    """
    Obtém todos os usuários do Supabase.
    @return Lista de usuários ou lista vazia em caso de erro
    """
    if not db_client: 
        return []
    
    try:
        result = db_client.table("users").select("*").execute()
        return result.data if result.data else []
    except Exception as e:
        print(f"[ERRO] Falha ao buscar usuários: {e}")
        return []

def add_user_cloud(user_data):
    """
    Adiciona usuário no Supabase.
    @param user_data: Dicionário com dados do usuário
    """
    if not db_client:
        print("[ERRO] Cliente Supabase não disponível")
        return
    
    try:
        db_client.table("users").insert(user_data).execute()
        print(f"[INFO] Usuário adicionado: {user_data.get('n', '?')}")
    except Exception as e:
        print(f"[ERRO] Falha ao adicionar usuário: {e}")

def del_user_cloud(uid):
    """
    Remove usuário do Supabase.
    @param uid: UID do usuário a remover
    """
    if not db_client:
        print("[ERRO] Cliente Supabase não disponível")
        return
    
    try:
        db_client.table("users").delete().eq("u", uid).execute()
        print(f"[INFO] Usuário removido: {uid}")
    except Exception as e:
        print(f"[ERRO] Falha ao remover usuário {uid}: {e}")

def log_forced_event(dev, action, user_uid, reason):
    """Loga um evento forçado manualmente com status UNK"""
    if db_client:
        try:
            db_client.table("access_logs").insert({
                "timestamp": datetime.now(pytz.utc).isoformat(),
                "dev": dev,
                "action": action,
                "user_uid": user_uid,
                "status": "UNK",
                "details": f"FORCED_ADMIN: {reason}"
            }).execute()
        except: pass

def check_transaction_ack():
    """Verifica se o ACK esperado chegou no buffer"""
    cmd = st.session_state.tx_cmd
    start_time = st.session_state.tx_start_time
    target = st.session_state.tx_target
    data = st.session_state.tx_data

    relevant_logs = [l for l in shared_state["buffer"] if l.get("raw_ts", 0) >= start_time]

    for log in relevant_logs:
        if target != "*" and log["dev"] != target:
            continue
        
        if cmd == "add" and log["action"] == "ADD" and log["status"] == "OK":
            if data.get("n") in log["details"]: return True
            
        elif cmd == "del" and log["action"] == "DEL" and log["status"] == "OK":
            if data.get("u") in log["details"]: return True

        elif cmd == "clear_db" and log["action"] == "DB_RESET" and log["status"] == "OK":
            return True

        elif cmd == "open" and log["action"] == "OPEN_REMOTE" and log["status"] == "OK":
            return True

    return False

# ============================================================
#           5. INTERFACE DO USUÁRIO (SIDEBAR)
# ============================================================

@st.fragment(run_every=2)
def render_system_status():
    st.subheader("Integridade do Sistema")
    
    now = time.time()
    uptime = now - shared_state["mqtt_connected_at"]
    
    offline_devs = []
    online_count = 0
    
    for door in KNOWN_DOORS:
        last_seen = shared_state["heartbeats"].get(door, 0)
        if (now - last_seen) < HEARTBEAT_TIMEOUT_SEC:
            online_count += 1
        else:
            offline_devs.append(door)
            
    if uptime < HEARTBEAT_TIMEOUT_SEC:
        st.info(f"⚪ Inicializando... ({int(HEARTBEAT_TIMEOUT_SEC - uptime)}s)")
    elif len(offline_devs) == 0:
        st.success(f"🟢 Sistema Online ({online_count}/{len(KNOWN_DOORS)})")
    elif len(offline_devs) == len(KNOWN_DOORS):
        st.markdown(f"⚫ **Sistema Offline**")
        st.error("Nenhum dispositivo conectado.")
    else:
        st.error(f"🔴 Falha Parcial ({len(offline_devs)} offline)")
        st.write("Dispositivos sem sinal:")
        for off in offline_devs:
            st.code(off)
    
    with st.expander("🛠️ Debug de Heartbeats"):
        st.write(f"Status MQTT: {shared_state.get('mqtt_status', '?')}")
        st.write(f"Uptime Conexão: {int(uptime)}s")
        for door in KNOWN_DOORS:
            ls = shared_state["heartbeats"].get(door, 0)
            if ls == 0:
                st.caption(f"{door}: Nunca visto")
            else:
                ago = int(now - ls)
                st.caption(f"{door}: {ago}s atrás")

with st.sidebar:
    if os.path.exists(LOGO_FILE):
        st.image(LOGO_FILE, width='stretch')
    else:
        st.title("TiConnecta")
        
    st.markdown("---")
    
    render_system_status()
    st.markdown("---")

    st.title("🔍 Filtros")

    buffer_devs = list(set([x['dev'] for x in shared_state["buffer"]])) if shared_state["buffer"] else []
    dynamic_doors = list(set(KNOWN_DOORS + buffer_devs))
    door_opts = [FILTER_ALL_DOORS] + dynamic_doors

    selected_doors_ui = st.multiselect("Portas", door_opts, default=[FILTER_ALL_DOORS])
    filter_dev_real = None if FILTER_ALL_DOORS in selected_doors_ui or not selected_doors_ui else selected_doors_ui

    action_opts = [FILTER_ALL_ACTIONS] + POSSIBLE_ACTIONS
    selected_actions_ui = st.multiselect("Tipo de Ação", action_opts, default=[FILTER_ALL_ACTIONS])
    filter_action_real = None if FILTER_ALL_ACTIONS in selected_actions_ui or not selected_actions_ui else selected_actions_ui

    filter_user = st.text_input("Buscar Usuário")
    filter_details = st.text_input("Buscar em Detalhes")
    st.markdown("---")

# ============================================================
#           MENU PRINCIPAL
# ============================================================
active_tab = st.radio("Menu", NAV_OPTIONS, horizontal=True, label_visibility="collapsed", key="nav_tab")
st.markdown("---")

# ============================================================
#           LÓGICA DE TRANSAÇÃO (BLOQUEANTE)
# ============================================================
if st.session_state.tx_status != "IDLE":
    ack_received = check_transaction_ack()
    if ack_received:
        cmd = st.session_state.tx_cmd
        data = st.session_state.tx_data
        if cmd == "add":
            db_data = data.copy()
            add_user_cloud(db_data)
            st.success("Usuário adicionado e confirmado pelo Hardware!")
        elif cmd == "del":
            del_user_cloud(data.get("u"))
            st.success("Usuário removido e confirmado pelo Hardware!")
        elif cmd == "clear_db":
            st.success("Base local do dispositivo limpa com sucesso!")
        elif cmd == "open":
            st.success("Acesso remoto concedido e confirmado!")
        time.sleep(TX_SUCCESS_DELAY_SECONDS)
        reset_tx()
        st.rerun()
    else:
        elapsed = time.time() - st.session_state.tx_start_time
        if elapsed > TX_TIMEOUT_SECONDS:
            st.session_state.tx_status = "TIMEOUT_DECISION"
        ack_container = st.container()
        with ack_container:
            st.markdown("---")
            if st.session_state.tx_status == "WAITING":
                with st.chat_message("assistant"):
                    st.write(f"📡 Aguardando confirmação do dispositivo **{st.session_state.tx_target}**...")
                    st.spinner("Sincronizando...")
                time.sleep(0.5)
                st.rerun()
            elif st.session_state.tx_status == "TIMEOUT_DECISION":
                st.error(f"⚠️ Sem resposta do dispositivo {st.session_state.tx_target}!")
                st.write("O dispositivo não confirmou a operação. O que deseja fazer?")
                col_d1, col_d2, col_d3 = st.columns(3)
                if col_d1.button("🔄 Tentar Novamente"):
                    st.session_state.tx_start_time = time.time()
                    st.session_state.tx_status = "WAITING"
                    send_signed_command(st.session_state.tx_target, st.session_state.tx_cmd, st.session_state.tx_data)
                    st.rerun()
                if col_d2.button("⚠️ Forçar (Status UNK)"):
                    cmd = st.session_state.tx_cmd
                    data = st.session_state.tx_data
                    if cmd == "add":
                        db_data = data.copy()
                        add_user_cloud(db_data)
                        log_forced_event(st.session_state.tx_target, "ADD", data.get("u"), "FORCED_NO_ACK")
                    elif cmd == "del":
                        del_user_cloud(data.get("u"))
                        log_forced_event(st.session_state.tx_target, "DEL", data.get("u"), "FORCED_NO_ACK")
                    elif cmd == "clear_db":
                        log_forced_event(st.session_state.tx_target, "DB_RESET", "SYSTEM", "FORCED_NO_ACK")
                    elif cmd == "open":
                        log_forced_event(st.session_state.tx_target, "OPEN_REMOTE", "ADMIN", "FORCED_NO_ACK")
                    st.warning("Operação realizada no Banco de Dados (Status: UNK).")
                    time.sleep(TX_FORCE_DELAY_SECONDS)
                    reset_tx()
                    st.rerun()
                if col_d3.button("❌ Cancelar"):
                    st.info("Operação cancelada. Nenhuma alteração feita.")
                    time.sleep(1)
                    reset_tx()
                    st.rerun()
            st.markdown("---")

    if st.session_state.tx_status != "IDLE":
        st.warning("Operação em andamento. Aguarde ou decida acima.")
        st.stop()

# ============================================================
#           CONTEÚDO DAS TABS
# ============================================================

if active_tab == "📡 Monitor (Logs)":
    col_t1, col_t2 = st.columns([4, 1])
    col_t1.subheader("📡 Logs")
    if col_t2.button("🔄 Recarregar"):
        shared_state["buffer"] = get_logs_from_supabase(hours_back=DEFAULT_HOURS_BACK)
        st.toast("Atualizado!", icon="✅")

    @st.fragment(run_every=FRAGMENT_UPDATE_INTERVAL_SEC)
    def render_logs():
        logs = shared_state["buffer"]
        if logs:
            df = pd.DataFrame(logs)
            if filter_dev_real: df = df[df['dev'].isin(filter_dev_real)]
            if filter_action_real: df = df[df['action'].isin(filter_action_real)]
            if filter_user: df = df[df['user'].str.contains(filter_user, case=False, na=False)]
            if filter_details: df = df[df['details'].str.contains(filter_details, case=False, na=False)]
            
            if not df.empty:
                st.dataframe(df, column_config={"time": "Hora", "dev": "Porta", "user": "Usuário"}, width='stretch', hide_index=True)
            else:
                st.info("Filtros ocultaram todos os logs.")
        else:
            st.info("📭 Nenhum registro recente.")
    render_logs()

elif active_tab == "👥 Usuários":
    st.header("Gerenciamento de Usuários")
    users = get_all_users()
    if users: st.dataframe(pd.DataFrame(users), width='stretch', hide_index=True)
    else: st.warning("Nenhum usuário.")

    with st.expander("➕ Novo Usuário"):
        with st.form("new_user"):
            n = st.text_input("Nome")
            u = st.text_input("UID (Tag)").upper()
            p = st.text_input("Senha", type="password")
            t_raw = st.text_input("TOTP (Base32)")
            perms = st.multiselect("Permissões", KNOWN_DOORS, default=KNOWN_DOORS)
            
            if st.form_submit_button("Salvar", type="primary"):
                t_hex = ""
                if t_raw:
                    try: t_hex = base64.b32decode(t_raw + "=" * ((8 - len(t_raw) % 8) % 8), casefold=True).hex()
                    except: pass
                
                new_u_data = {"n": n, "u": u, "p": p, "t": t_hex, "a": False, "perms": perms}
                
                target_dest = "*"
                if len(perms) < len(KNOWN_DOORS) and len(perms) > 0:
                    if len(perms) == 1: target_dest = perms[0]
                    else: target_dest = ",".join(perms)
                
                start_tx(target_dest, "add", new_u_data)
                st.rerun()

    with st.expander("🗑️ Deletar"):
        u_del = st.selectbox("UID", [x['u'] for x in users] if users else [])
        if st.button("Apagar"):
            user_obj = next((x for x in users if x['u'] == u_del), None)
            if user_obj:
                perms = user_obj.get('perms', [])
                dest = "*" 
                if perms and len(perms) == 1: dest = perms[0]
                
                start_tx(dest, "del", {"u": u_del})
                st.rerun()

elif active_tab == "🛠️ Sistema":
    st.header("Central de Comando")
    target_door = st.selectbox("🎯 Alvo", ["*"] + KNOWN_DOORS)
    c1, c2 = st.columns([1, 1])
    
    if c1.button("🔓 ABRIR", type="primary"): 
        if target_door == "*":
            st.error("⛔ Não é permitido abrir todas as portas simultaneamente.")
        else:
            start_tx(target_door, "open", {})
            st.rerun()
        
    if c2.button("🔄 SYNC COMPLETO"):
        if st.session_state.tx_status != "IDLE":
            st.warning("Existe uma transação pendente. Cancele-a ou aguarde.")
        else:
            try:
                with st.status("Iniciando sincronização...", expanded=True) as status:
                    
                    # 1. Limpeza
                    status.write("🗑️ (1/3) Limpando banco local do dispositivo...")
                    if not send_signed_command(target_door, "clear_db"):
                        status.update(label="❌ Falha de comunicação no Clear DB.", state="error")
                        st.stop()
                    
                    time.sleep(3) 
                    
                    # 2. Filtragem Robusta
                    status.write("📂 (2/3) Processando usuários...")
                    all_users = get_all_users()
                    
                    users_to_sync = []
                    import ast 

                    for usr in all_users:
                        raw_perms = usr.get('perms', [])
                        
                        if raw_perms is None:
                            raw_perms = []

                        if isinstance(raw_perms, str):
                            try:
                                if raw_perms.strip().startswith("["):
                                    raw_perms = ast.literal_eval(raw_perms)
                                else:
                                    raw_perms = [raw_perms]
                            except:
                                raw_perms = []
                        
                        # Verifica se deve incluir
                        if target_door == "*" or target_door in raw_perms:
                            users_to_sync.append(usr)
                            
                    total = len(users_to_sync)
                    
                    # Debug visual caso falhe
                    if total == 0:
                        st.write("🛑 Debug - Usuários encontrados no banco mas ignorados:")
                        st.json([{"n": u.get('n'), "perms_raw": u.get('perms')} for u in all_users[:3]])
                        status.update(label=f"⚠️ Nenhum usuário compatível com '{target_door}' encontrado.", state="error")
                        st.stop()

                    # 3. Envio
                    progress_bar = st.progress(0)
                    status.write(f"📤 (3/3) Enviando {total} usuários...")
                    
                    for i, usr in enumerate(users_to_sync):
                        payload = {
                            "n": usr.get("n"),
                            "u": usr.get("u"),
                            "p": usr.get("p"),
                            "t": usr.get("t"),
                            "a": usr.get("a", False)
                        }
                        
                        status.write(f"Enviando: {usr.get('n')} ({i+1}/{total})")
                        send_signed_command(target_door, "add", payload)
                        
                        progress_bar.progress((i + 1) / total)
                        time.sleep(1.2)
                    
                    status.update(label="✅ Sincronização Finalizada!", state="complete")
                    
                time.sleep(1)
                st.rerun()

            except Exception as e:
                st.error(f"Erro fatal no Sync: {e}")