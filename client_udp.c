/*
 * Code du client
 */
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define SIZE 100
#define PORT 9600

int main(int argc, char *argv[]){

    // Var
    int sockfd;                          // Descripteur de socket
    struct sockaddr_in addr_local;       // Struct local
    struct sockaddr_in addr_serveur;     // Struct serveur
    struct hostent *host;                // Pointeur Struct host
    char buffer[SIZE];                   // Chaine entrée au clavier
    int taille_chaine;                   // Taille de la chaine

    // Socket()
    sockfd = socket(PF_INET, SOCK_DGRAM, 0); // SOCK_DGRAM datagram

    // Struct host
    host = gethostbyname(argv[1]);
    
    // Local
    memset(&addr_local, 0, sizeof(addr_local));
    addr_local.sin_family = AF_INET;
    addr_local.sin_port = htons(PORT);
    addr_local.sin_addr.s_addr = htonl(INADDR_ANY);   // IP locale
  
    // Serveur
        
    memset(&addr_serveur, 0, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;
    addr_serveur.sin_port = htons(PORT);
    addr_serveur.sin_addr = *(struct in_addr *)host->h_addr_list[0]; 

    // Bind()
    bind(sockfd, (struct sockaddr *)&addr_local, sizeof(addr_local));

    // Boucle de messages
    while (1) {

        // Read()
        taille_chaine = read(0, &buffer,SIZE);
        
        // Message vide pour fermer
        if (taille_chaine <= 1) break;
        
        // Sendto()
        sendto(sockfd, buffer, taille_chaine, 0, (struct sockaddr*)&addr_serveur, sizeof(addr_serveur));
    
    }

    // Close()
    close(sockfd);

    return 0;
}
