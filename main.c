#include"headers.h"

main()
{
    int choice, nb;
    char numero[20],type[20];
    float montant;
    do
    {
        puts("MENU");
        puts("1. Creation compte");
        puts("2. Liste de tous les comptes");
        puts("3. Rechercher un compte");
        puts("4. Depot");
        puts("5. Retrait");
        puts("6. Liste operations");
        puts("7. Nombre de comptes");
        puts("8. liste Comptes d'un client");
        puts("9. liste Operations d'un compte");
        puts("10. liste Operations d'un compte par type (depot/retrait)");
        puts("11. Nombre d'operation par compte");
        puts("12. Nombre d'operation d'un compte par type");
        puts("13. Bloquer un compte");
        puts("14. Quitter");
        do
        {
            puts("Faites un choix !");
            scanf("%d",&choice);
        }
        while(choice<1 || choice>14);
        switch(choice)
        {
        case 1:

            creerCompte();
            PAUSE
            CLEAR
            break;
        case 2:
            puts("Liste des comptes");
            listerComptes();
            PAUSE
            CLEAR
            break;
        case 3:
            fflush(stdin);
            puts("Donner le numero de compte a rechercher");
            gets(numero);
            ACCOUNT *account = rechercherCompteParNumero(numero);
            if(account != NULL)
            {
                puts("Compte Trouver");
                afficherCompte(*account);
            }
            else
            {
                puts("Compte introuvable");
            }
            PAUSE
            CLEAR
            break;
        case 4:
            fflush(stdin);
            puts("Donner le numero de compte a deposer");
            gets(numero);
            do
            {
                puts("Donner le montant a deposer");
                scanf("%f",&montant);
            }
            while(montant<=0);
            depot(numero, montant);
            PAUSE
            CLEAR
            break;
        case 5:
            fflush(stdin);
            puts("Donner le numero de compte a retirer");
            gets(numero);
            do
            {
                puts("Donner le montant a retirer");
                scanf("%f",&montant);
            }
            while(montant<=0);
            retrait(numero, montant);
            PAUSE
            CLEAR
            break;
        case 6:
            puts("Liste des operations");
            listerOperations();
            PAUSE
            CLEAR
            break;
        case 7:
            nb = nombreComptes();
            if(nb != 0)
                printf("Nombre de comptes : %d\n", nb);
            else
                puts("Aucun compte");
            PAUSE
            CLEAR
            break;
        case 8:
            printf("Entrer le numero telephone du client: ");
            fflush(stdin);
            fgets(numero,20,stdin);
            listerComptesDuClient(numero);
            PAUSE
            CLEAR
            break;
        case 9:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero,20,stdin);
            listerOperationsParCompte(numero);
            PAUSE
            CLEAR
            break;
        case 10:
            printf("Numero de compte : ");
            fflush(stdin);
            fgets(numero,20,stdin);
            printf("Type (depot / retrait) : ");
            fflush(stdin);
            fgets(type,20,stdin);
            listerOperationsParType(numero, type);
            PAUSE
            CLEAR
            break;
        case 11:
            printf("Numero de compte  : ");
            fflush(stdin);
            fgets(numero,20,stdin);
            nb = nombreOperationsParCompte(numero);
            if(nb != 0)
                printf("Nombre d'operation par compte : %d\n", nb);
            else
                puts("Aucun compte");
            PAUSE
            CLEAR
            break;
        case 12:
            printf("Numero de compte  : ");
            fflush(stdin);
            fgets(numero,20,stdin);
            printf("Type  : ");
            fflush(stdin);
            fgets(type,20,stdin);
            nb=nombreOperationsParCompteEtType(numero,type);
                        if(nb != 0)
                printf("Nombre d'operation d'un compte par type : %d\n", nb);
            else
                puts("Aucun compte");
            PAUSE
            CLEAR
            break;
        case 13:
            puts("Donner le numero de compte a bloque");
            fflush(stdin);
            fgets(numero,20,stdin);
            desactiverCompte(numero);
            PAUSE
            CLEAR
            break;

        case 14:
            quitterApplication();
        }
    }
    while(!(choice==14));
}
