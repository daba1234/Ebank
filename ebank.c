#include"headers.h"
#include <stdarg.h>
DATETIME getCurrentDateTime()
{
    DATETIME dt;

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    dt.jour    = tm.tm_mday;
    dt.mois    = tm.tm_mon + 1;
    dt.annee   = tm.tm_year + 1900;
    dt.heure   = tm.tm_hour;
    dt.minute  = tm.tm_min;
    dt.seconde = tm.tm_sec;

    return dt;
}

void afficherDateTime(DATETIME dt)
{
    printf("%02d/%02d/%d %c %02d:%02d:%02d\n",
           dt.jour,dt.mois,dt.annee,133,dt.heure,dt.minute,dt.seconde);
}
//
char *generateNumeroCLIENT()
{
    FILE* file = fopen(FILE_CUSTOMERS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_CUSTOMERS);
    int nb = (int)taille/sizeof(ACCOUNT);
    nb++;
    sprintf(numero, "CLT-%03d", nb);
    return numero;
}

char *generateNumeroCompte()
{
    FILE* file = fopen(FILE_ACCOUNTS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_ACCOUNTS);
    int nb = (int)taille/sizeof(ACCOUNT);
    nb++;
    sprintf(numero, "CPT-%03d", nb);
    return numero;
}

char *generateNumeroOperation()
{
    FILE* file = fopen(FILE_OPERATIONS, "rb");
    char* numero = malloc(20);
    long taille = getFileSize(FILE_OPERATIONS);
    int nb = (int)taille/sizeof(OPERATION);
    nb++;
    sprintf(numero, "OP-%03d", nb);
    return numero;
}

//
void creerClient()
{
   CUSTOMER cust;

   puts("saisie un nom");
    fflush(stdin);
    fgets(cust.nom,50,stdin);
     puts("saisie un prenom");
    fflush(stdin);
    fgets(cust.prenom,50,stdin);
     puts("saisie un numero de telephone");
    fflush(stdin);
     fgets(cust.tel,20,stdin);
    CUSTOMER *existe = rechercheParTelephone(cust.tel);
    if(existe != NULL)
    {
        printf("Client avec ce numero deja existant\n");
        free(existe);
        return;
    }
        strcpy(cust.numero,generateNumeroCLIENT());
         cust.nbcomptes = 0;
   saveCustomerInFile(FILE_CUSTOMERS,cust);
   printf(" %s - %s %s  %s information du client bien recu!\n",cust.numero, cust.prenom, cust.nom, cust.tel);


}
void creerCompte()
{

    printf("\n Creation d'un nouveau compte \n");
    printf(" 1. Nouveau client                \n");
    printf(" 2. Client existant               \n");
    int choix = 0;
    do
    {
        printf("Votre choix (1 ou 2) : ");

       fflush(stdin);
     scanf("%d", &choix);


    }
    while (choix < 1 || choix > 2);

    CUSTOMER *owner = NULL;

    if (choix == 1)
    {
        creerClient();
       CUSTOMER telClient;
        printf("Confirmez le telephone du client cree : ");
        fflush(stdin);
         fgets(telClient.tel,20,stdin);
        owner = rechercheParTelephone(telClient.tel);

        if (owner == NULL)
        {
            printf(" Client introuvable veillez verifier le telephone saisi.\n");
            return;
        }
    }

    else
    {

        printf("entrer le Numero de telephone  |\n");
            char telClient[20];
            fflush(stdin);
            fgets(telClient,20,stdin);

            owner = rechercheParTelephone(telClient);
            if (owner == NULL)
            {
                printf("Aucun client avec ce telephone.\n");
                return;
            }
        printf("\nClient trouve :\n");
        printf("  Numero   : %s\n", owner->numero);
        printf("  Nom      : %s %s\n", owner->prenom, owner->nom);
        printf("  Tel      : %s\n", owner->tel);
        printf("  Comptes  : %d compte(s) existant(s)\n", owner->nbcomptes);
        printf("\nConfirmer la creation du compte pour ce client ? (o/n) : ");
        char confirm[4];
        gets(confirm);
        if (confirm[0] != 'o' && confirm[0] != 'O')
        {
            printf(" Creation annulee.\n");
            return;
        }
    }

    ACCOUNT a;
    memset(&a, 0, sizeof(ACCOUNT));
    strncpy(a.numero, generateNumeroCompte(), sizeof(a.numero) - 1);
    a.owner     = *owner;
    a.balance   = 0.0;
    a.createdAt = getCurrentDateTime();
    strcpy(a.status, "ACTIF");

    strncpy(owner->comptes[owner->nbcomptes], a.numero,
            sizeof(owner->comptes[0]) - 1);
    owner->nbcomptes++;
    updateCustomerInFile(FILE_CUSTOMERS, *owner);

    saveAccountInFile(FILE_ACCOUNTS, a);
    printf("\nCompte %s cree avec succes pour %s %s.\n",
           a.numero, owner->prenom, owner->nom);
}



void updateCustomerInFile(char filename[], CUSTOMER updated)
{
    FILE *f = fopen(filename, "r+b");

    CUSTOMER c;
    while (fread(&c, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(c.numero, updated.numero) == 0)
        {
            fseek(f, -(long)sizeof(CUSTOMER), SEEK_CUR);
            fwrite(&updated, sizeof(CUSTOMER), 1, f);
            break;
        }
    }
    fclose(f);
}


void updateAccountInFile(char filename[], ACCOUNT updated)
{
    FILE *f = fopen(filename, "r+b");
    if (!f) { perror("updateAccountInFile"); return; }
    ACCOUNT a;
    while (fread(&a, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(a.numero, updated.numero) == 0)
        {
            fseek(f, -(long)sizeof(ACCOUNT), SEEK_CUR);
            fwrite(&updated, sizeof(ACCOUNT), 1, f);
            break;
        }
    }
    fclose(f);
}

void listerComptes()
{
    ACCOUNT acc;
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    rewind(f);
    printf("\n==========================================================================================================================================================\n");
    printf("| %-10s | %-19s | %-18s | %-29s | %-29s | %-29s |\n",
           "NUMERO",
           "DATE CREATION",
           "SOLDE",
           "NOM",
           "PRENOM",
           "TELEPHONE");
    printf("===========================================================================================================================================================\n");
    while(fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        afficherCompte(acc);
    }
    printf("==========================================================================================================================================================\n");
    fclose(f);
}

ACCOUNT *rechercherCompteParNumero(char numeroCompte[])
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    ACCOUNT *acc = malloc(sizeof(ACCOUNT));
    if (f == NULL)
    {
        return NULL;
    }
    while (fread(acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcasecmp(numeroCompte, acc->numero) == 0)
        {
            fclose(f);
            return acc;
        }
    }
    fclose(f);
    free(acc);
    return NULL;
}

CUSTOMER *rechercheParTelephone(char telephone[])
{
    FILE *f = fopen(FILE_CUSTOMERS, "rb");
    CUSTOMER *cust = malloc(sizeof(CUSTOMER));

    if (f == NULL)
    {
        free(cust);
        return NULL;
    }

    while (fread(cust, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcasecmp(telephone, cust->tel) == 0)
        {
            fclose(f);
            return cust;
        }
    }

    fclose(f);
    free(cust);
    return NULL;
}

void depot(char numeroCompte[], float amount)
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if(acc != NULL)
    {
        acc->balance += amount;
        fseek(f, -sizeof(ACCOUNT), SEEK_CUR);
        fwrite(acc, sizeof(ACCOUNT), 1, f);
        printf("Depot de %.2f effectue sur le compte %s.\n", amount, numeroCompte);
        OPERATION op;
        op.account = *acc;
        op.amount = amount;
        strcpy(op.numero, generateNumeroOperation());
        op.operationDate = getCurrentDateTime();
        strcpy(op.type, "DEPOT");
        saveOperationInFile(FILE_OPERATIONS, op);
    }
    else
    {
        printf("Compte %s introuvable.\n", numeroCompte);
    }
    fclose(f);
}

void retrait(char numeroCompte[], float montant)
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb+");
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if(acc != NULL)
    {
        if(acc->balance > montant)
        {
            acc->balance -= montant;
            fseek(f, -sizeof(ACCOUNT), SEEK_CUR);
            fwrite(acc, sizeof(ACCOUNT), 1, f);
            printf("Retrait de %.2f effectue sur le compte %s.\n", montant, numeroCompte);
            OPERATION op;
            op.account = *acc;
            op.amount = montant;
            strcpy(op.numero, generateNumeroOperation());
            op.operationDate = getCurrentDateTime();
            strcpy(op.type, "RETRAIT");
            saveOperationInFile(FILE_OPERATIONS, op);
        }
        else
        {
            puts("Solde insuffisant.");
        }
    }
    else
    {
        printf("Compte %s introuvable.\n", numeroCompte);
    }
    fclose(f);
}

void listerOperations()
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    rewind(f);
    printf("\n========================================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-30s | %-17s |\n",
           "NUMERO",
           "DATE OPERATION",
           "MONTANT",
           "NUMERO COMPTE",
           "TYPE OPERATION");
    printf("========================================================================================================\n");
    while(fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        afficherOperation(op);
    }
    printf("========================================================================================================\n");
    fclose(f);
}


void listerComptesDuClient(char telClient[])
{
    CUSTOMER *c = rechercheParTelephone(telClient);
    if (!c)
    {
        printf(" Client %s introuvable.\n", telClient);
        return;
    }
    printf(" Telephone du client: %s - %s %s \n",
           c->tel, c->prenom, c->nom);
    if (c->nbcomptes == 0)
    {
        puts("Ce client n'a aucun compte.");
        return;
    }
    for (int i = 0; i < c->nbcomptes; i++)
    {
        ACCOUNT *a = rechercherCompteParNumero(c->comptes[i]);
        if (a)
            afficherCompte(*a);
    }
    printf("Total : %d compte(s)\n", c->nbcomptes);
}

void listerOperationsParCompte(char numeroCompte[])
{
OPERATION op;
    int trouve = 0;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (f == NULL)
    {
        printf("Aucune operation enregistree.\n");
        return;
    }
    printf("\n========================================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-30s | %-17s |\n",
           "NUMERO", "DATE OPERATION", "MONTANT", "NUMERO COMPTE", "TYPE OPERATION");
    printf("========================================================================================================\n");
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcmp(op.account.numero, numeroCompte) == 0)
        {
            afficherOperation(op);
            trouve = 1;
        }
    }
    printf("========================================================================================================\n");
    if (!trouve)
        printf("Aucune operation trouvee pour le compte %s.\n", numeroCompte);
    fclose(f);
}

void listerOperationsParType(char numeroCompte[], char type[])
{
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f)
        { puts("Aucune operation enregistree.");
    return; }
    OPERATION op;
    int count = 0;
    printf(" Operations [%s] du compte %s \n", type, numeroCompte);
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if (strcmp(op.account.numero, numeroCompte) == 0 &&
            strcmp(op.type, type) == 0)
        {
            afficherOperation(op);
            count++;
        }
    }
    fclose(f);
    if (count == 0)
        printf("Aucune operation de type '%s' pour le compte %s.\n",
               type, numeroCompte);
    else
        printf("Total : %d operation(s) de type '%s'\n", count, type);
}

int nombreOperationsParCompte(char numeroCompte[])
{
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) return 0;
    OPERATION op;
    int count = 0;
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
        if (strcasecmp(numeroCompte, op.account.numero) == 0)
            count++;
    fclose(f);
    return count;
}

int nombreOperationsParCompteEtType(char numeroCompte[], char type[])
{
    OPERATION op;
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    int nb = 0;
    if(f == NULL)
        return 0;
    while(fread(&op, sizeof(OPERATION), 1, f) == 1)
    {
        if(strcasecmp(numeroCompte, op.account.numero) == 0 && strcasecmp(type, op.type) == 0)
            nb++;
    }
    fclose(f);
    return nb;
}
int nombreComptes()
{
    long taille = getFileSize(FILE_ACCOUNTS);
    return (int)taille/sizeof(ACCOUNT);
}

int quitterApplication()
{
    puts("Bye Bye !");
    return 0;
}

long getFileSize(char filename[])
{
    FILE *f = fopen(filename, "rb");
    long taille = 0;
    if (f == NULL)
    {
        printf("Erreur ouverture fichier.\n");
        return -1;
    }
    fseek(f, 0, SEEK_END);
    taille = ftell(f);
    fclose(f);
    return taille;
}

void saveAccountInFile(char filename[], ACCOUNT acc)
{
    FILE *f = fopen(filename, "ab");
    fwrite(&acc, sizeof(ACCOUNT), 1, f);
    fclose(f);
}

void saveCustomerInFile(char filename[], CUSTOMER cust)
{
    FILE *f = fopen(filename, "ab");
    fwrite(&cust, sizeof(CUSTOMER), 1, f);
    fclose(f);
}

void saveOperationInFile(char filename[], OPERATION op)
{
    FILE *f = fopen(filename, "ab");
    fwrite(&op, sizeof(OPERATION), 1, f);
    fclose(f);
}

void afficherCompte(ACCOUNT acc)
{
    printf("| %-10s | %02d/%02d/%04d %02d:%02d:%02d | %-18.2f | %-29s | %-29s | %-29s |\n",
           acc.numero,
           acc.createdAt.jour,
           acc.createdAt.mois,
           acc.createdAt.annee,
           acc.createdAt.heure,
           acc.createdAt.minute,
           acc.createdAt.seconde,
           acc.balance,
           acc.owner.nom,
           acc.owner.prenom,
           acc.owner.tel);
}

void afficherOperation(OPERATION op) {
    printf("| %-10.10s | %02d/%02d/%04d %02d:%02d:%02d | %-12.2f | %-30s | %-17s |\n",
           op.numero,
           op.operationDate.jour,
           op.operationDate.mois,
           op.operationDate.annee,
           op.operationDate.heure,
           op.operationDate.minute,
           op.operationDate.seconde,
           op.amount,
           op.account.numero,
           op.type);
}

void desactiverCompte(char numeroCompte[])
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    ACCOUNT acc;
    int trouve = 0;
    while(fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if(strcasecmp(numeroCompte, acc.numero) == 0)
        {
            if(strcmp(acc.status, "INACTIF") == 0)
            {
                puts("Ce compte est deja desactive.");
                trouve = 1;
                break;
            }
            if(acc.balance > 0)
            {
                OPERATION op;
                op.account = acc;
                op.amount = acc.balance;
                strcpy(op.numero, generateNumeroOperation());
                op.operationDate = getCurrentDateTime();
                strcpy(op.type, "RETRAIT");
                saveOperationInFile(FILE_OPERATIONS, op);
                printf("Retrait de %.2f effectue sur le compte %s.\n", acc.balance, numeroCompte);
            }
            acc.balance = 0;
            strcpy(acc.status, "INACTIF");
            fseek(f, -(long)sizeof(ACCOUNT), SEEK_CUR);
            fwrite(&acc, sizeof(ACCOUNT), 1, f);
            printf("Compte %s bloquer avec succes.\n", numeroCompte);
            trouve = 1;
            break;
        }
    }
    if(!trouve)
    {
        printf("Compte %s introuvable.\n", numeroCompte);
    }
    fclose(f);
}




