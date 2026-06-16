#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "cryptPolybe.h"

/* 
   static: en C, une fonction statique est une fonction dont la portée est 
   limitée au fichier dans lequel elle est définie. La fonction ne peut donc 
   pas être appelée depuis d'autres fichiers, ce qui aide à éviter les conflits 
   de noms et à encapsuler du code. 
*/
char* encryptPolybe(char* msg) {
   int sz = strlen(msg);

   char* res = malloc((2 * sz + 1) * sizeof(char));
   if (res == NULL) {
      perror("POLYBE 00");
      exit(23);
   }

   static char square[8][8] = {
      {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'},
      {'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P'},
      {'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X'},
      {'Y', 'Z', '0', '1', '2', '3', '4', '5'},
      {'6', '7', '8', '9', ' ', '!', '"', '#'},
      {'$', '%', '&', '\'', '(', ')', '*', '+'},
      {',', '-', '.', '/', ':', ';', '<', '='},
      {'>', '?', '@', '[', '\\', ']', '^', '_'}
   };

   char c;
   int i = sz;
   int found = -1;
   // pointeur donc il te donne l'adresse a l'indice 0 ! 
   char* m1 = msg;
   char* m2 = res;
   while(i != 0) {
      i--;
      found = -1;

      for(int j = 0; j < 8; j++){
         for(int k = 0; k < 8; k++){
            c = square[j][k];
            if(*m1 == c){
               // permet de convertir un nombre en caractere
               *m2 = j + '0';
               m2++;
               *m2 = k + '0';
               m2++;
               found = 1;
               break;
            }
         }

         if(found == 1){
            break;
         }
      }
      m1++;
   }
  
   *m2 = '\0';
   return res;
}


char* decryptPolybe(char* msg) {
   int sz = strlen(msg);

   char* res = malloc((sz / 2 + 1) * sizeof(char));
   if (res == NULL) {
      perror("POLYBE 00");
      exit(23);
   }

   static char square[8][8] = {
      {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'},
      {'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P'},
      {'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X'},
      {'Y', 'Z', '0', '1', '2', '3', '4', '5'},
      {'6', '7', '8', '9', ' ', '!', '"', '#'},
      {'$', '%', '&', '\'', '(', ')', '*', '+'},
      {',', '-', '.', '/', ':', ';', '<', '='},
      {'>', '?', '@', '[', '\\', ']', '^', '_'}
   };
 
   char* m1 = msg;
   char* m2 = res;

   int index1 = 0;
   int index2 = 0;

   while(*m1 != '\0' && *(m1 + 1) != '\0'){

      index1 = *m1 - '0';
      m1++;
      index2 = *m1 - '0';
      
      *m2 = square[index1][index2];
      m2++;
      m1++;
   }
  
   *m2 = '\0';
   return res;
}
