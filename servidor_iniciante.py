import socket

# Cria um socket TCP (SOCK_STREAM) usando IPv4 (AF_INET)
servidor = socket.socket(socket.AF_INET, socket.SOCK_STREAM)

# Associa o servidor ao IP local e a uma porta (ex: 5000)
servidor.bind(("127.0.0.1", 5000))
servidor.listen(1)

print("Servidor rodando na porta 5000... Aguardando aluno...")

# Aceita a conexao de um cliente
conexao, endereco = servidor.accept()
print(f"Conectado com: {endereco}")

# Recebe ate 1024 bytes de dados e decodifica para texto
dados = conexao.recv(1024).decode("utf-8")
print(f"Mensagem recebida: {dados}")

# Responde ao cliente e encerra
conexao.send("Login recebido pelo servidor!".encode("utf-8"))
conexao.close()
servidor.close()
