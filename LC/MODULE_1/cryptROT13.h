#ifndef _CRYPTROT13_H_
#define _CRYPTROT13_H_

// PAS DE POST CAR PAS DE MODIFICATION DANS SE FICHIER

/*
* PRE  : msg : La chaine de cractere qui ai demander a encrypter suivant la methode de chiffrement ROT13
* RES  : Retourne la chaine de caractere qui a ete encrypter.
*/
char* encryptROT13 (char* msg);


/*
* PRE  : msg : La chaine de cractere qui ai demander a decrypter suivant la methode de chiffrement ROT13
* RES  : Retourne la chaine de caractere qui a ete decrypter.
*/
char* decryptROT13 (char* msg);

// A NE PAS OUBLIER
#endif