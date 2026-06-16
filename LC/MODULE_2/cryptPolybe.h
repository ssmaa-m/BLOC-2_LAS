#ifndef _CRYPTPOLYBE_H_
#define _CRYPTPOLYBE_H_

// PAS DE POST CAR PAS DE MODIFICATION DANS SE FICHIER

/*
* PRE  : msg : La chaine de cractere qui ai demander a encrypter suivant la methode de chiffrement POLYBE
* RES  : Retourne la chaine de caractere qui a ete encrypter.
*/
char* encryptPolybe (char* msg);


/*
* PRE  : msg : La chaine de cractere qui ai demander a decrypter suivant la methode de chiffrement POLYBE
* RES  : Retourne la chaine de caractere qui a ete decrypter.
*/
char* decryptPolybe (char* msg);

// A NE PAS OUBLIER
#endif