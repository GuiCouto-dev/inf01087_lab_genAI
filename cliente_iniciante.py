import socket

cliente = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# Conecta no mesmo IP e porta onde o servidor esta escutando
cliente.connect(("127.0.0.1", 5000))

usuario = input("Digite seu cartao UFRGS: ")
senha = input("Digite sua senha: ")

# Envia os dados juntos em texto simples
mensagem = f"LOGIN:{usuario}:{senha}"
cliente.send(mensagem.encode("utf-8"))

# Aguarda a resposta do servidor
resposta = cliente.recv(1024).decode("utf-8")
print(f"Servidor respondeu: {resposta}")

cliente.close()
