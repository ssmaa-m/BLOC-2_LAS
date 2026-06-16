#ifndef _CRYPTMORSE_H_
#define _CRYPTMORSE_H_

// PAS DE POST CAR PAS DE MODIFICATION DANS SE FICHIER

/*
* PRE  : msg : La chaine de cractere qui ai demander a encrypter suivant la methode de chiffrement MORSE
* RES  : Retourne la chaine de caractere qui a ete encrypter.
*/
char* encryptMorse (char* msg);


/*
* PRE  : msg : La chaine de cractere qui ai demander a decrypter suivant la methode de chiffrement MORSE
* RES  : Retourne la chaine de caractere qui a ete decrypter.
*/
char* decryptMorse (char* msg);

// A NE PAS OUBLIER
#endif