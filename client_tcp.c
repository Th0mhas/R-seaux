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
    struct sockaddr_in addr_serveur;     // Struct serveur
    struct hostent *host;                // Pointeur Struct host
    char buffer[SIZE];                   // Chaine entrée au clavier
    int taille_chaine;                   // Taille de la chaine
    int statusConnection = -1;           // Status Connection Serveur

    // Socket()
    sockfd = socket(PF_INET, SOCK_STREAM, 0); //SOCK_STREAM flux 
    
    // Struct host
    host = gethostbyname(argv[1]);

    // Serveur
    memset(&addr_serveur, 0, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;
    addr_serveur.sin_port = htons(PORT);
    addr_serveur.sin_addr = *(struct in_addr *)host->h_addr_list[0]; // Récupère l'IP du struct

    while(statusConnection == -1){
        // Connect()
        statusConnection = connect(sockfd, (struct sockaddr *)&addr_serveur, sizeof(addr_serveur));
    }   

    // Boucle de messages
    while (1) {

        // Read()
        taille_chaine = read(0, buffer, SIZE);

        // Message vide pour fermer
        if (taille_chaine <= 1) break;

        // Write()
        write(sockfd, buffer, taille_chaine);
        
    }

    // Close()
    close(sockfd);

    return 0;
}
