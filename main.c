#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ======================= STRUCTURES ==========================

// Liste chaînée des numéros
struct Numero {
    char num[20];
    struct Numero* suivant;
};

// Contact = Noeud de liste
struct Contact {
    char nom[20];
    char prenom[20];
    char lien[20];
    struct Numero* numeros;
    struct Contact* suivant;
};

typedef struct Contact* Annuaire;

// ======================= FONCTIONS ===========================

// Créer un nouveau numéro
struct Numero* CreerNumero(char* n) {
    struct Numero* newNum = malloc(sizeof(struct Numero));
    strcpy(newNum->num, n);
    newNum->suivant = NULL;
    return newNum;
}

// Ajouter un numéro dans la liste
void AjouterNumero(struct Numero** liste, char* n) {
    struct Numero* newNum = CreerNumero(n);
    newNum->suivant = *liste;
    *liste = newNum;
}

// 4.Rechercher contact
struct Contact* RechercherContact(Annuaire A, char* nom, char* prenom) {
    while (A != NULL) {
        if (strcmp(A->nom, nom) == 0 && strcmp(A->prenom, prenom) == 0)
            return A;
        A = A->suivant;
    }
    return NULL;
}

//1. Ajouter un contact
void AjouterContact(Annuaire* A, char* nom, char* prenom, char* lien, struct Numero* nums) {
    struct Contact* c = malloc(sizeof(struct Contact));
    strcpy(c->nom, nom);
    strcpy(c->prenom, prenom);
    strcpy(c->lien, lien);
    c->numeros = nums;
    c->suivant = *A;
    *A = c;
}

//3. Supprimer un contact
void SupprimerContact(Annuaire* A, char* nom, char* prenom) {
    struct Contact* cur = *A;
    struct Contact* prec = NULL;

    while (cur != NULL) {
        if (strcmp(cur->nom, nom) == 0 && strcmp(cur->prenom, prenom) == 0) {
            if (prec == NULL) *A = cur->suivant;
            else prec->suivant = cur->suivant;
            free(cur);
            return;
        }
        prec = cur;
        cur = cur->suivant;
    }
}

//2. Modifier
void ModifierContact(Annuaire A, char* nom, char* prenom,
                     char* nn, char* np, char* nl) {
    struct Contact* c = RechercherContact(A, nom, prenom);
    if (c == NULL) return;
    strcpy(c->nom, nn);
    strcpy(c->prenom, np);
    strcpy(c->lien, nl);
}



// Affichage simple
void Afficher(Annuaire A, char* titre) {
    printf("\n=== %s ===\n", titre);
    struct Numero* n;
    while (A) {
        printf("%s %s (%s): ", A->prenom, A->nom, A->lien);
        n = A->numeros;
        while (n) {
            printf("[%s] ", n->num);
            n = n->suivant;
        }
        printf("\n");
        A = A->suivant;
    }
}


// ======================= MAIN ================================

int main() {

    Annuaire A = NULL;

    // 1. Ajouter contacts
    struct Numero* nums1 = NULL;
    AjouterNumero(&nums1, "0666662065");
    AjouterContact(&A, "HASSAS", "HASNA", "famille", nums1);

    struct Numero* nums2 = NULL;
    AjouterNumero(&nums2, "0541023719");
    AjouterNumero(&nums2, "0663731074");
    AjouterContact(&A, "HASSAS", "AMHAMED", "BABA", nums2);

    struct Numero* nums3 = NULL;
    AjouterNumero(&nums3, "0664286153");
    AjouterContact(&A, "AMRAWI", "NASIRA", "MAMA", nums3);

    struct Numero* nums4 = NULL;
    AjouterNumero(&nums4, "0697909276");
    AjouterContact(&A, "HASSAS", "FARAH", "ANA", nums4);

    struct Numero* nums5= NULL;
    AjouterNumero(&nums5, "0697909276");
    AjouterContact(&A, "HASSAS", "NABILA", "famille", nums4);

    Afficher(A, "Annuaire initial ");

    // 2. Modifier un contact
    ModifierContact(A, "HASSAS", "HASNA", "HASSAS", "NABILA", "famille");
    Afficher(A, "Après modification");

    // 3. Supprimer un contact
    SupprimerContact(&A, "HASSAS", "FARAH");
    Afficher(A, "Après suppression");

    // 4. Rechercher contact

  /*  printf("\n Rechercher \n");
    Contact*C RechercherContact(A,"HASSAS","AMHAMED ");
    if

*/
    return 0;
}
