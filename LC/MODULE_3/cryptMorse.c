#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#include "cryptMorse.h"


char* encryptMorse(char* msg) {

   int taille = strlen(msg);

   static char* morse[26] = {
      ".-",
      "-...",
      "-.-.",
      "-..",
      ".",
      "..-.",
      "--.",
      "....",
      "..",
      ".---",
      "-.-",
      ".-..",
      "--",
      "-.",
      "---",
      ".--.",
      "--.-",
      ".-.",
      "...",
      "-",
      "..-",
      "...-",
      ".--",
      "-..-",
      "-.--",
      "--..",
   };

   char* chaine = malloc(taille * 6 + 1);

   if(chaine == NULL){
      return NULL;
   }

   chaine[0] = '\0';

   for(int i = 0; i < taille; i++){
      char c = toupper(msg[i]);
      
      if(c >= 'A' && c <= 'Z'){
         int index = c - 'A';
         strcat(chaine , morse[index]);
         strcat(chaine , " ");
      }else if(c == ' '){
         strcat(chaine , "   ");
      }
   }
   return chaine;
}


char* decryptMorse(char* msg) {

   static char* morse[26] = {
      ".-",
      "-...",
      "-.-.",
      "-..",
      ".",
      "..-.",
      "--.",
      "....",
      "..",
      ".---",
      "-.-",
      ".-..",
      "--",
      "-.",
      "---",
      ".--.",
      "--.-",
      ".-.",
      "...",
      "-",
      "..-",
      "...-",
      ".--",
      "-..-",
      "-.--",
      "--..",
   };

   int taille = strlen(msg);
   char* chaine = malloc(taille + 1);

   if(chaine == NULL){
      return NULL;
   }

   chaine[0] = '\0';

   char temp[6];
   int index = 0;
   int position = 0;
   int posResultat = 0;

   while(index < taille){

      if(index + 2 < taille && msg[index] == ' ' && msg[index + 1] == ' ' && msg[index + 2] == ' '){
         chaine[posResultat] = ' ';
         index = index + 3;
         posResultat++;
      } else if(msg[index] == ' '){
         index++;
      } else{
         position = 0;
         while(index < taille && msg[index] != ' '){
            temp[position++] = msg[index++];
         }
            temp[position] = '\0';
            int indexLettre = -1;

         for(int i = 0; i < 26; i++){
            if(strcmp(temp , morse[i]) == 0){
               indexLettre = i;
            }
         }

         if(indexLettre != -1){
            chaine[posResultat++] = indexLettre + 'A';
         }
      }
   }
   chaine[posResultat] = '\0';
   return chaine;
} 