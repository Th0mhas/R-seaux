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

    //Var
    int sockfd;                          // Descripteur de socket serveur
    struct sockaddr_in addr_serveur;     // Struct serveur
    struct sockaddr_in addr_client;      // Struct client
    socklen_t addr_client_size;          // taille adresse client
    char buffer[SIZE];                   // Chaine entrée au clavier
    int taille_chaine;                   // Taille de la chaine

    // Socket()
    sockfd = socket(PF_INET, SOCK_DGRAM, 0); // SOCK_DGRAM datagram

    // Serveur
    memset(&addr_serveur, 0, sizeof(addr_serveur));
    addr_serveur.sin_family = AF_INET;                 // la famille d'adresse
    addr_serveur.sin_addr.s_addr = htonl(INADDR_ANY);  // l'adresse IP
    addr_serveur.sin_port = htons(PORT);               // le port
    
    // Bind()
    bind(sockfd, (struct sockaddr *)&addr_serveur, sizeof(addr_serveur));

    while (1) {

        addr_client_size = sizeof(addr_client); 

        // Recvfrom()
        taille_chaine = recvfrom(sockfd, buffer, SIZE, 0, (struct sockaddr *)&addr_client, &addr_client_size);

        if(taille_chaine !=-1){

            // Write()
            write(1, buffer, taille_chaine);  
        }
        
    }
    
    // Close()
    close(sockfd);

    return 0;
}
