#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <netdb.h> 
#include <fcntl.h> 
 
#define N  100 // nombre d'octets par trame 
#define ERROR  (-1) 
/**************************************programme principal *************************************/ 
int main(int nbrarg,char *arg[]) 
{ 
/*************************************déclarations des variables *********************************/ 
 struct sockaddr_in sockAddr,sock; 
 int client,serveur; 
 int longaddr,result,err; 
               char msg[N+1]; 
/*************************************affichage : serveur en écoute  ******************************/ 
            printf("Serveur en Ecoute...\n"); 
/*************************************création du socket coté serveur ***************************/ 
 serveur=socket(PF_INET,SOCK_STREAM,IPPROTO_TCP); 
/****************************initialisation de la structure sockAddr  ****************************/ 
 sockAddr.sin_family=PF_INET;  
 sockAddr.sin_port=htons(2000); 
 sockAddr.sin_addr.s_addr=0; 
 longaddr=sizeof(sockAddr); 
/****************************   attachement de la socket coté serveur ***************************/ 
 err=bind(serveur,(struct sockaddr*)&sockAddr,longaddr); 
/****************************   gestion d’erreur d’attachement   *********************************/ 
 if(err==ERROR) printf("Erreur de bind\n"); 
/****************************   serveur en écoute d’un appel de connexion **********************/ 
 err=listen(serveur,3); 
/****************************   gestion d’erreur de connexion   *********************************/ 
if(err==ERROR) printf("Erreur de listen\n"); 
/***************************** *   acceptation de connexion *************************************/ 
 client=accept(serveur,(struct sockaddr*)&sockAddr,&longaddr); 
 /* on transforme la suite de caractères en une chaine */ 
 /* en rajoutant le caractère fin de chaine */ 
  
result=read(client,msg,N); 
 *(msg+result)='\0'; 
 printf("Message recu (%d octets) : [%s]\n",result,msg); 
 
/*************************** *   fermeture de la connexion avec le client ************************/ 
             close(client); 
/******************************** *   libération du serveur  ***************************************/ 
close(serveur); 
     
return 0; 
}  
