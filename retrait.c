#include <stdio.h>
#include <string.h>
#include <ctype.h> // isdigit
#include <stdlib.h>// pour atoi()

 char entree[20];
    int n=0 ,i ,id=0, compar=0, tentative,numero_compte , fix , choix  ;
    float montant_retrait;
    char mot_passe[10];
    int nb_clients,  numero=0;

    typedef struct {
        int num;
        char mot_pass[10];
        float montant ;
    }client ;

    client cl[3];

    client c;


// Vérifie si la saisie est bien un nombre
// la fonction permet de verifier si le nombre saisie est une chaine de caractere avec isdigit
//La fonction isdigit() prend un entier en argument (qui représente un caractère) et renvoie une valeur différente de zéro (vrai) si le caractère est un chiffre décimal. Sinon, elle renvoie zéro (faux).
int est_numerique(const char *saisie) {
    for (int i = 0; saisie[i] != '\0'; i++) {
        if (!isdigit(saisie[i])) {
            return 0;
        }
    }
    return 1;
}
void charger_clients() {
    FILE *f = fopen("clients.txt", "r");
    if (f == NULL) return;

    while (fscanf(f, "%d %s %f", &cl[nb_clients].num, cl[nb_clients].mot_pass, &cl[nb_clients].montant) != EOF) {
        nb_clients++;
    }
    fclose(f);
}
void enregistrer_client( client c) {
    FILE *f = fopen("clients.txt", "a");
    if (f != NULL) {
        fprintf(f, "%d %s %.2f\n", c.num, c.mot_pass, c.montant);
        fclose(f);
    }
}
//int trouver_client( numero) {
//    for (int i = 0; i < nb_clients; i++) {
//        if (cl[i].num == numero) {
//            return i;
//        }
//    }
//    return -1;
//}

int main(){


    strcpy(cl[0].mot_pass, "Alice");
    cl[0].num = 23;
    cl[0].montant = 15.5;
    strcpy(cl[1].mot_pass, "ami");
    cl[1].num = 30;
    cl[1].montant = 16.5;
    strcpy(cl[2].mot_pass, "aze");
    cl[2].num = 40;
    cl[2].montant = 17.5;



    for(int i=0; i<3; i++){
            c.num=cl[i].num;
           strcpy(c.mot_pass,cl[i].mot_pass);
            c.montant=cl[i].montant;
     enregistrer_client(c);
    }


    charger_clients();
    while(1){
        tentative=0;

        while (tentative <3){
           // printf("Entrez votre numero de compte : \n");
          //  scanf("%d", &numero_compte);
          //verification de saisie avec convertion de chaine de caractere en chiffre
          while (1) {
            printf("Entrez votre numero de compte : \n");
            scanf("%s", entree);

            if (est_numerique(entree)) {
                numero_compte = atoi(entree); // convertir en entier
                break;
            }else{
                printf("Erreur : veuillez entrer uniquement des chiffres.\n");
            }
            }

            for(int i=0; i<3; i++){
                if(numero_compte==cl[i].num){
                    compar=1;
                    id=i;
                }
            }
            if(compar==1) {
                break;
            }else{
                printf("!!!!!!numero de compte  incorrect !!!!\n");
                tentative++;
            }
        }

        if (tentative==3){
            printf("!!!!!!!Trop de tentatives!!!!!!!!\n\n");
            printf("!!!!!!!Trop de tentatives!!!!!!!!\n");
            printf("!!!!!!!bye bye!!!!!!!!\n\n");
            //continue;  // redémarre depuis le début du programme
            break;
        }
        tentative=0;

        while (tentative <3){
            printf("Entrez votre mot de passe : \n\n");
            scanf("%s", mot_passe);
           // mot_passe[strcspn(mot_passe, "\n")] = '\0';
           // for(int i=0; i<3; i++){
            //    if (strcmp(mot_passe,cl[i].mot_pass ) == 0) {
             //       compar=1;
             //       fix=i;
             //   }


            if(strcmp(cl[id].mot_pass ,mot_passe)==0) {
                break;
            }else{
                printf("mot de passe incorrect !!!!\n");
                tentative++;
            }
        }
       if (tentative==3){
            printf("!!!!!!!Trop de tentatives!!!!!!!!\n\n");
            continue;  // redémarre depuis le début du programme
        }
        // Menu apres connexion réussie
        do {
            printf("\n=== MENU ===\n");
            printf("1. Consulter le solde\n");
            printf("2. Faire un retrait\n");
            printf("3. Quitter\n");


            while (1) {
                printf("Choisissez une option : ");
                scanf("%s", entree);

            if (est_numerique(entree)) {
                choix = atoi(entree); // convertir en entier
                break;
            } else {
                printf("Erreur : veuillez entrer uniquement des chiffres.\n");
            }
            }

            switch (choix) {
                case 1:
                    printf("Votre solde est de %f FCFA\n",cl[fix].montant );
                    break;
                case 2:
                    printf("Entrez le montant a retirer :\n ");
                    scanf("%f", &montant_retrait);
                    if (montant_retrait <= 0) {
                        printf("!!!!Montant invalide.!!!!!!!!!\n");
                    } else if (montant_retrait > cl[fix].montant ) {
                        printf("!!!!!!!!!Fonds insuffisants.!!!!!!!!!!!\n");
                    } else {
                        cl[fix].montant  -= montant_retrait;
                        printf("Retrait de %f FCFA effectue.\n", montant_retrait);
                        printf("Nouveau solde : %f FCFA\n", cl[fix].montant );
                    }
                    break;

                case 3:
                    printf("Deconnexion. Merci d’avoir utilise notre service.\n\n");
                    FILE *f = fopen("clients.txt", "w");
                    for (int j = 0; j < nb_clients; j++) {
                        fprintf(f, "%d %s %.2f\n", cl[j].num, cl[j].mot_pass, cl[j].montant);
                    }
                    fclose(f);
                    break;

                default:
                    printf("Option invalide.\n");
            }
        } while (choix != 3);

        break;
    }
return 0;}
