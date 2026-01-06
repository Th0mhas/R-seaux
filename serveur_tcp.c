/*
 * Code du serveur
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 9600
#define SIZE 100 

int main(int argc, char *argv[]){

    // Var
    int sockfd;                          // Descripteur de socket serveur
    int clientfd;                        // Descripteur de socket client
    struct sockaddr_in addr_serveur;     // Struct serveur
    struct sockaddr_in addr_client;      // Struct client
    socklen_t  addr_client_size;         // taille adresse client
    char buffer[SIZE];                   // Chaine entrée au clavier
    int taille_chaine;                   // Taille de la chaine

    // Socket()
    sockfd = socket(PF_INET, SOCK_STREAM, 0); //SOCK_STREAM flux

    // Serveur
    memset(&addr_serveur, 0, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;              // la famille d'adresse
    addr_serveur.sin_addr.s_addr = htonl(INADDR_ANY); // l'adresse IP
    addr_serveur.sin_port = htons(PORT);            // le port
    
    // Bind()
    bind(sockfd, (struct sockaddr *)&addr_serveur, sizeof(addr_serveur));

    // Listen()
    listen(sockfd, 5);

    while(1){

        addr_client_size = sizeof(addr_client);
        // Accept()
        clientfd = accept(sockfd, (struct sockaddr *)&addr_client, &addr_client_size);

        if (clientfd < 0) {
            continue;
        }

        while ((taille_chaine = read(clientfd, buffer, SIZE)) > 0) {

            // Write()
            write(1, buffer, taille_chaine);
        }
        // Close(Client)
        close(clientfd);
    }
    
    // Close(Serveur)
    close(sockfd);
    return 0;
}
