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
