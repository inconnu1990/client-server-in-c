#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <netdb.h> 
#include <fcntl.h> 
#define ERROR  (-1) 
 
/************************************ prototypes des fonctions utilisées ************************/ 
int init_connect_serveur(char * ,int); 
struct sockaddr_in init_socket();
/************************************* programme principal *************************************/ 
int main(int nbrarg,char *arg[]) 
{ 
        struct sockaddr_in sockAddr; 
        int serveur,nConnect,nSend; 
        char *msg= "Bonjour Serveur!"; 
        char *IP = "127.0.0.1"; 
        int port=2000; 
/***************************création du socket coté client ***********************************/ 
        serveur=init_connect_serveur(IP,port); 
        sockAddr=init_socket(IP,port); 
/******************************** connection **************************************************/ 
 nConnect=connect(serveur,(struct sockaddr*)&sockAddr,sizeof(sockAddr)); 
/*************************gestion d'erreur de connection *************************************/ 
 if(nConnect==ERROR) printf("Erreur de connexion !!!\n"); 
/************************* envoi de données ******************************************/ 
 nSend=write(serveur,msg,strlen(msg)); 
/******************************** affichage ***********************************************/ 
 printf("Message de %d octet(s) [%s] envoye...\n",nSend,msg); 
 printf("Inet : %s\n",inet_ntoa(sockAddr.sin_addr.s_addr)); 
/****************************** libération  de la connection  *********************************/ 
 close(serveur); 
/***********************************************************************************************/ 
 return 0; 
}  
/*------------------------déclaration des fonctions-------------------------*/ 
 
/***********************  fonction d'initialisation de la connexion ****************************/ 
int init_connect_serveur(char *IP,int port) 
{ int serveur; 
 serveur=socket(PF_INET,SOCK_STREAM,IPPROTO_TCP); 
 return serveur; 
} 
/****************************fonction d'initialisation du socket*******************************/ 
struct sockaddr_in  init_socket(char *IP,int port ) 
{ 
         struct sockaddr_in sockAddr; 
         sockAddr.sin_family=PF_INET; 
 sockAddr.sin_port=htons(port); 
 sockAddr.sin_addr.s_addr=inet_addr(IP); 
        return sockAddr;  
} 