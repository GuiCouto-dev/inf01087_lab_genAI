# inf01087_lab_genAI
Laboratório de Introdução à CIC, uso de LLM

## Relatório:
Nome: Guilherme Rodrigues Couto.
IA utilizada: Gemini.
data de uso: 01/12/2026 
versão: Gemini Plus
link da conversa: https://share.gemini.google/hfuPohR2Ew0O

## Explicação Conceitual sobre Redes de Computadores:
Primeiro pedi para o Gemini me explicar o conceito de Redes de Computadores e ele me trouxe uma explicação mais técnica sobre o assunto para alguém que tem um certo conhecimento sobre computação, depois pedi para me explicar o mesmo assunto com o propósito de explicar para outros alunos de cursos que não são da área da informática e ele me trouxe uma resposta mais "mastigada" e com exemplos para que pessoas leigas no assunto possam entender.

## Geração de código: 
**Prompt que eu utilizei:** Faça um pequeno programa sobre redes de computadores.
**Código Gerado:**
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PACOTES 20
#define TAM_PAYLOAD 8

typedef struct {
    int id;
    char ip_origem[16];
    char ip_destino[16];
    char dados[TAM_PAYLOAD + 1];
    int perdido;
} Pacote;

void simular_rede(Pacote rede[], int total, int usar_tcp) {
    printf("\n--- TRANSMITINDO PELA REDE (%s) ---\n", usar_tcp ? "Protocolo TCP" : "Protocolo UDP");

    // 1. Simula interferencia / perda de pacotes no roteamento (25% de chance)
    for (int i = 0; i < total; i++) {
        if ((rand() % 100) < 25) {
            rede[i].perdido = 1;
            printf("[Roteador] Pacote #%d (%s -> %s) PERDIDO no caminho!\n",
                   rede[i].id, rede[i].ip_origem, rede[i].ip_destino);
        } else {
            rede[i].perdido = 0;
        }
    }

    // 2. Embaralha a ordem de chegada (simulando rotas diferentes na internet)
    for (int i = total - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Pacote temp = rede[i];
        rede[i] = rede[j];
        rede[j] = temp;
    }

    printf("\n--- CHEGADA NO DESTINO ---\n");
    for (int i = 0; i < total; i++) {
        if (!rede[i].perdido) {
            printf("Recebido Pacote #%d | Dados: \"%s\"\n", rede[i].id, rede[i].dados);
        }
    }

    // 3. Tratamento pelo protocolo no destino
    if (usar_tcp) {
        printf("\n[TCP] Solicitando retransmissao dos pacotes perdidos...\n");
        for (int i = 0; i < total; i++) {
            if (rede[i].perdido) {
                rede[i].perdido = 0;
                printf("[TCP] Pacote #%d retransmitido com sucesso!\n", rede[i].id);
            }
        }

        // Reordena os pacotes pelo ID original (Bubble Sort simples)
        for (int i = 0; i < total - 1; i++) {
            for (int j = 0; j < total - i - 1; j++) {
                if (rede[j].id > rede[j + 1].id) {
                    Pacote temp = rede[j];
                    rede[j] = rede[j + 1];
                    rede[j + 1] = temp;
                }
            }
        }
    }

    // 4. Remonta a mensagem final
    printf("\nMensagem final reconstruida: \"");
    for (int i = 0; i < total; i++) {
        if (!rede[i].perdido) {
            printf("%s", rede[i].dados);
        } else {
            printf("[???]");
        }
    }
    printf("\"\n");
}

int main() {
    srand((unsigned int)time(NULL));

    char mensagem[] = "Acesso ao Moodle UFRGS via eduroam concluido!";
    Pacote pacotes[MAX_PACOTES];
    int len = (int)strlen(mensagem);
    int total_pacotes = (len + TAM_PAYLOAD - 1) / TAM_PAYLOAD;

    if (total_pacotes > MAX_PACOTES) total_pacotes = MAX_PACOTES;

    // Camada de Transporte/Rede: Fatiamento e Encapsulamento
    for (int i = 0; i < total_pacotes; i++) {
        pacotes[i].id = i + 1;
        strcpy(pacotes[i].ip_origem, "10.15.20.42");   // IP Privado (Aluno)
        strcpy(pacotes[i].ip_destino, "143.54.2.10");  // IP Servidor UFRGS
        strncpy(pacotes[i].dados, mensagem + (i * TAM_PAYLOAD), TAM_PAYLOAD);
        pacotes[i].dados[TAM_PAYLOAD] = '\0';
        pacotes[i].perdido = 0;
    }

    printf("Mensagem original: \"%s\"\n", mensagem);
    printf("Total de pacotes gerados: %d (max %d bytes por pacote)\n", total_pacotes, TAM_PAYLOAD);

    // Faz uma copia para testar UDP e TCP com os mesmos pacotes originais
    Pacote copia_udp[MAX_PACOTES];
    Pacote copia_tcp[MAX_PACOTES];
    memcpy(copia_udp, pacotes, sizeof(pacotes));
    memcpy(copia_tcp, pacotes, sizeof(pacotes));

    simular_rede(copia_udp, total_pacotes, 0); // Modo UDP
    simular_rede(copia_tcp, total_pacotes, 1); // Modo TCP

    return 0;
}

**Explicação do código:** É um programa em C que simula o funcionamento de uma rede de computadores para você demonstrar na prática aos seus colegas. Ele ilustra como uma mensagem grande é fatiada em pacotes (com IP de origem, IP de destino e número de sequência) e compara o envio via TCP (que garante a entrega e reordena) com o UDP (que entrega mais rápido, mas pode perder ou embaralhar pacotes no caminho).

**Análise crítica da solução produzida:** Acredito que foi um programa bem complexom que ele criou mas muito bem organizade e comentado para que seja mais fácil de entender o código.

**Resposta com novo prompt:** 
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

# 1- Como as respostas diferem?
As respostas estão bem diferentes pois na primeira ele utilizou uma linguagem de programação que eu tiro muitoas dúvidas com ele (C) e então ele deu um exemplo naquilo que ele mais "vê" eu utilizar, a segunda resposta veio bem melhor construída pois a LLM trabalha melhor com mais detalhes.

# 2- O assistente de IA foi fiel ao seu comando?
Sim, acredito que hoje em dia eles estão bem confiáveis aos comandos dos usuários, mas em 2022 lembro que era diferente e tinha muitas respostas erradas.

# 3- Você compreendeu a solução proposta pela IA?
Sim, o Gemini demonstrou tudo bem organizado e comentado, o que facilitou meu entendimento.

# 4- Como você verificou se os programas estavam corretos e adequados? 
Eu verifiquei mais olhando e entendendo através dos meus conhecimentos adquiridos em aulas teóricas e práticas.

## Declaração de uso de IA:
Este trabalho utilizou uma ferramenta de IA generativa para auxiliar na geração de explicações e exemplos de código.

As respostas foram revisadas, testadas e verificadas pelo autor antes de serem incluídas no relatório.







