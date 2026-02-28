#include "headers.h"

static void stripNL(char *s)
{
    size_t len = strlen(s);
    if (len > 0 && s[len-1] == '\n') s[len-1] = '\0';
}

main()
{
    int choice, nb;
    char numero[45], type[20];
    float montant;

    do
    {
        puts("\n========== MENU ==========");
        puts("1.  Creation compte");
        puts("2.  Liste de tous les comptes");
        puts("3.  Rechercher un compte");
        puts("4.  Depot");
        puts("5.  Retrait");
        puts("6.  Liste operations");
        puts("7.  Nombre de comptes");
        puts("8.  Liste Comptes d'un client");
        puts("9.  Liste Operations d'un compte");
        puts("10. Liste Operations d'un compte par type");
        puts("11. Nombre d'operations par compte");
        puts("12. Nombre d'operations d'un compte par type");
        puts("13. Bloquer un compte");
        puts("14. Quitter");
        puts("==========================");

        do
        {
            puts("Faites un choix !");
            scanf("%d", &choice);
        }
        while (choice < 1 || choice > 14);

        switch (choice)
        {
        case 1:
            creerCompte();
            PAUSE CLEAR
            break;

        case 2:
            puts("Liste des comptes");
            listerComptes();
            PAUSE CLEAR
            break;

        case 3:
            fflush(stdin);
            puts("Numero de compte a rechercher :");
            fgets(numero, 45, stdin);
            stripNL(numero);
            {
                ACCOUNT *account = rechercherCompteParNumero(numero);
                if (account != NULL)
                {
                    puts("Compte trouve :");
                    afficherCompte(*account);
                }
                else
                    puts("Compte introuvable.");
            }
            PAUSE CLEAR
            break;

        case 4:
            fflush(stdin);
            puts("Numero de compte pour le depot :");
            fgets(numero, 45, stdin);
            stripNL(numero);
            montant = 0;
            do
            {
                puts("Montant a deposer :");
                scanf("%f", &montant);
            }
            while (montant <= 0);
            depot(numero, montant);
            PAUSE CLEAR
            break;

        case 5:
            fflush(stdin);
            puts("Numero de compte pour le retrait :");
            fgets(numero, 45, stdin);
            stripNL(numero);
            montant = 0;
            do
            {
                puts("Montant a retirer :");
                scanf("%f", &montant);
            }
            while (montant <= 0);
            retrait(numero, montant);
            PAUSE CLEAR
            break;

        case 6:
            puts("Liste des operations");
            listerOperations();
            PAUSE CLEAR
            break;

        case 7:
            nb = nombreComptes();
            if (nb != 0)
                printf("Nombre de comptes : %d\n", nb);
            else
                puts("Aucun compte.");
            PAUSE CLEAR
            break;

        case 8:
            printf("Telephone du client : ");
            fflush(stdin);
            fgets(numero, 20, stdin);
            stripNL(numero);
            listerComptesDuClient(numero);
            PAUSE CLEAR
            break;

        case 9:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero, 45, stdin);
            stripNL(numero);
            listerOperationsParCompte(numero);
            PAUSE CLEAR
            break;

        case 10:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero, 45, stdin);
            stripNL(numero);
            printf("Type (DEPOT / RETRAIT) : ");
            fflush(stdin);
            fgets(type, 20, stdin);
            stripNL(type);
            listerOperationsParType(numero, type);
            PAUSE CLEAR
            break;

        case 11:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero, 45, stdin);
            stripNL(numero);
            nb = nombreOperationsParCompte(numero);
            if (nb != 0)
                printf("Nombre d'operations : %d\n", nb);
            else
                puts("Aucune operation pour ce compte.");
            PAUSE CLEAR
            break;

        case 12:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero, 45, stdin);
            stripNL(numero);
            printf("Type (DEPOT / RETRAIT) : ");
            fflush(stdin);
            fgets(type, 20, stdin);
            stripNL(type);
            nb = nombreOperationsParCompteEtType(numero, type);
            if (nb != 0)
                printf("Nombre d'operations de type '%s' : %d\n", type, nb);
            else
                printf("Aucune operation de type '%s' pour ce compte.\n", type);
            PAUSE CLEAR
            break;

        case 13:
            puts("Numero de compte a bloquer :");
            fflush(stdin);
            fgets(numero, 45, stdin);
            stripNL(numero);
            desactiverCompte(numero);
            PAUSE CLEAR
            break;

        case 14:
            quitterApplication();
            break;
        }
    }
    while (choice != 14);
}
