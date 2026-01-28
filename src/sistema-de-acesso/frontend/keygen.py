import os
import ctypes
import binascii

CRYPTO_SECRETKEYBYTES = 2560
CRYPTO_PUBLICKEYBYTES = 1312
KEY_FILE = "dilithium_secret.key"
PUB_KEY_FILE = "dilithium_public.c"
DLL_FILE = "dilithium.dll"

class DilithiumLib:
    def __init__(self, dll_path):
        if not os.path.exists(dll_path):
            raise FileNotFoundError(f"A biblioteca '{dll_path}' não foi encontrada. Compile-a com GCC primeiro.")
        self.lib = ctypes.CDLL(os.path.abspath(dll_path))
        
        self.lib.pqcrystals_dilithium2_ref_keypair.argtypes = [
            ctypes.POINTER(ctypes.c_ubyte),
            ctypes.POINTER(ctypes.c_ubyte)
        ]
        print(f"✅ DLL '{dll_path}' carregada com sucesso.")

def generate_pqc_keypair():
    print("GERADOR DE CHAVES")
    
    if os.path.exists(KEY_FILE):
        print(f"⚠️ Aviso: Arquivo '{KEY_FILE}' já existe. Sobrescrevendo.")

    try:
        pqc_lib = DilithiumLib(DLL_FILE)
        
        pk_buffer = (ctypes.c_ubyte * CRYPTO_PUBLICKEYBYTES)()
        sk_buffer = (ctypes.c_ubyte * CRYPTO_SECRETKEYBYTES)()
        

        res = pqc_lib.lib.pqcrystals_dilithium2_ref_keypair(
            pk_buffer,
            sk_buffer
        )

        if res != 0:
            print(f"❌ Erro interno na DLL: Código {res}")
            return

        sk_bytes = bytes(sk_buffer)
        with open(KEY_FILE, "wb") as f:
            f.write(sk_bytes)
            
        pk_bytes = bytes(pk_buffer)
        pk_hex_array = ', '.join([f"0x{b:02X}" for b in pk_bytes])
        
        c_content = f"const uint8_t PQC_PUB_KEY[{CRYPTO_PUBLICKEYBYTES}] = {{ {pk_hex_array} }};"
        
        with open(PUB_KEY_FILE, "w") as f:
            f.write(c_content)
            
        print(f"\n✅ SUCESSO! Chave Secreta salva em: **{KEY_FILE}** ({len(sk_bytes)} bytes).")
        print(f"✅ SUCESSO! Chave Pública (C-Array) salva em: **{PUB_KEY_FILE}** ({len(pk_bytes)} bytes).")
        print("\nPRÓXIMO PASSO: Copie o CONTEÚDO de dilithium_public.c e COLE-O no arquivo pqlast.ino.")
        print("Sera bem no topo, substituindo o array de chave pública de exemplo. Depois é so compilar e enviar pro Arduino!")
        
    except FileNotFoundError as e:
        print(f"❌ Erro: {e}")
    except Exception as e:
        print(f"❌ Erro: {e}")

if __name__ == "__main__":
    generate_pqc_keypair()