#include "headers.h"


static void stripNewline(char *s)
{
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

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
    printf("%02d/%02d/%d %02d:%02d:%02d\n",
           dt.jour, dt.mois, dt.annee,
           dt.heure, dt.minute, dt.seconde);
}


long getFileSize(char filename[])
{
    FILE *f = fopen(filename, "rb");
    if (f == NULL) return 0;

    fseek(f, 0, SEEK_END);
    long taille = ftell(f);
    fclose(f);
    return taille;
}


char *generateNumeroCLIENT()
{
    static char numero[20];
    long taille = getFileSize(FILE_CUSTOMERS);
    int nb = (int)(taille / sizeof(CUSTOMER));
    nb++;
    sprintf(numero, "CLT-%03d", nb);
    return numero;
}

char *generateNumeroCompte()
{
    static char numero[20];
    long taille = getFileSize(FILE_ACCOUNTS);
    int nb = (int)(taille / sizeof(ACCOUNT));
    nb++;
    sprintf(numero, "CPT-%03d", nb);
    return numero;
}

char *generateNumeroOperation()
{
    static char numero[20];
    long taille = getFileSize(FILE_OPERATIONS);
    int nb = (int)(taille / sizeof(OPERATION));
    nb++;
    sprintf(numero, "OP-%03d", nb);
    return numero;
}

void saveAccountInFile(char filename[], ACCOUNT acc)
{
    FILE *f = fopen(filename, "ab");
    if (!f) { perror("saveAccountInFile"); return; }
    fwrite(&acc, sizeof(ACCOUNT), 1, f);
    fclose(f);
}

void saveCustomerInFile(char filename[], CUSTOMER cust)
{
    FILE *f = fopen(filename, "ab");
    if (!f) { perror("saveCustomerInFile"); return; }
    fwrite(&cust, sizeof(CUSTOMER), 1, f);
    fclose(f);
}

void saveOperationInFile(char filename[], OPERATION op)
{
    FILE *f = fopen(filename, "ab");
    if (!f) { perror("saveOperationInFile"); return; }
    fwrite(&op, sizeof(OPERATION), 1, f);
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
            fseek(f, -(long)(sizeof(ACCOUNT)), SEEK_CUR);
            fwrite(&updated, sizeof(ACCOUNT), 1, f);
            fflush(f);
            break;
        }
    }
    fclose(f);
}

void updateCustomerInFile(char filename[], CUSTOMER updated)
{
    FILE *f = fopen(filename, "r+b");
    if (!f) { perror("updateCustomerInFile"); return; }
    CUSTOMER c;
    while (fread(&c, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(c.numero, updated.numero) == 0)
        {
            fseek(f, -(long)(sizeof(CUSTOMER)), SEEK_CUR);
            fwrite(&updated, sizeof(CUSTOMER), 1, f);
            fflush(f);
            break;
        }
    }
    fclose(f);
}

ACCOUNT *rechercherCompteParNumero(char numeroCompte[])
{
    static ACCOUNT acc;
    stripNewline(numeroCompte);
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    if (f == NULL) return NULL;
    while (fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(numeroCompte, acc.numero) == 0)
        {
            fclose(f);
            return &acc;
        }
    }
    fclose(f);
    return NULL;
}

CUSTOMER *rechercheParTelephone(char telephone[])
{
    static CUSTOMER cust;
    stripNewline(telephone);
    FILE *f = fopen(FILE_CUSTOMERS, "rb");
    if (f == NULL) return NULL;
    while (fread(&cust, sizeof(CUSTOMER), 1, f) == 1)
    {
        if (strcmp(telephone, cust.tel) == 0)
        {
            fclose(f);
            return &cust;
        }
    }
    fclose(f);
    return NULL;
}


void creerClient()
{
    CUSTOMER cust;
    memset(&cust, 0, sizeof(CUSTOMER));

    puts("Saisir un nom :");
    fflush(stdin);
    fgets(cust.nom, 50, stdin);
    stripNewline(cust.nom);

    puts("Saisir un prenom :");
    fgets(cust.prenom, 50, stdin);
    stripNewline(cust.prenom);

    puts("Saisir un numero de telephone :");
    fgets(cust.tel, 20, stdin);
    stripNewline(cust.tel);

    CUSTOMER *existe = rechercheParTelephone(cust.tel);
    if (existe != NULL)
    {
        printf("Un client avec ce numero existe deja.\n");
        return;
    }

    strcpy(cust.numero, generateNumeroCLIENT());
    cust.nbcomptes = 0;
    saveCustomerInFile(FILE_CUSTOMERS, cust);
    printf(" %s - %s %s  %s\n", cust.numero, cust.prenom, cust.nom, cust.tel);
}


void creerCompte()
{
    printf("\n=== Creation d'un nouveau compte ===\n");
    printf(" 1. Nouveau client\n");
    printf(" 2. Client existant\n");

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

        fflush(stdin);
        creerClient();

        char tel[20];
        printf("Confirmez le telephone du client cree : ");
        fflush(stdin);
        fgets(tel, 20, stdin);
        stripNewline(tel);
        owner = rechercheParTelephone(tel);
        if (owner == NULL)
        {
            printf("Client introuvable. Verifiez le telephone saisi.\n");
            return;
        }
    }
    else
    {
        char telClient[20];
        printf("Numero de telephone du client : ");
        fflush(stdin);
        fgets(telClient, 20, stdin);
        stripNewline(telClient);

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
        printf("  Comptes  : %d compte(s)\n", owner->nbcomptes);

        printf("Confirmer la creation ? (o/n) : ");
        char confirm[4];
        fflush(stdin);
        fgets(confirm, 4, stdin);
        if (confirm[0] != 'o' && confirm[0] != 'O')
        {
            printf("Creation annulee.\n");
            return;
        }
    }

    if (owner->nbcomptes >= MAX_ACCOUNTS_PER_CLIENT)
    {
        printf("Ce client a atteint la limite de %d comptes.\n", MAX_ACCOUNTS_PER_CLIENT);
        return;
    }

    ACCOUNT a;
    memset(&a, 0, sizeof(ACCOUNT));
    strcpy(a.numero, generateNumeroCompte());
    a.owner     = *owner;
    a.balance   = 0.0;
    a.createdAt = getCurrentDateTime();
    strcpy(a.status, "ACTIF");

    strncpy(owner->comptes[owner->nbcomptes], a.numero, sizeof(owner->comptes[0]) - 1);
    owner->nbcomptes++;
    updateCustomerInFile(FILE_CUSTOMERS, *owner);

    saveAccountInFile(FILE_ACCOUNTS, a);
    printf("\n Compte %s cree pour %s %s.\n", a.numero, owner->prenom, owner->nom);
}


void listerComptes()
{
    FILE *f = fopen(FILE_ACCOUNTS, "rb");
    if (!f) { puts("Aucun compte enregistre.");
    return; }
    ACCOUNT acc;
    printf("\n==========================================================================================================================================================\n");
    printf("| %-10s | %-19s | %-18s | %-29s | %-29s | %-29s |\n",
           "NUMERO", "DATE CREATION", "SOLDE", "NOM", "PRENOM", "TELEPHONE");
    printf("===========================================================================================================================================================\n");
    while (fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
        afficherCompte(acc);
    printf("==========================================================================================================================================================\n");
    fclose(f);
}

void listerOperations()
{
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) { puts("Aucune operation enregistree."); return; }
    OPERATION op;
    printf("\n========================================================================================================\n");
    printf("| %-10s | %-19s | %-12s | %-30s | %-17s |\n",
           "NUMERO", "DATE OPERATION", "MONTANT", "NUMERO COMPTE", "TYPE OPERATION");
    printf("========================================================================================================\n");
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
        afficherOperation(op);
    printf("========================================================================================================\n");
    fclose(f);
}

void listerComptesDuClient(char telClient[])
{
    stripNewline(telClient);
    CUSTOMER *c = rechercheParTelephone(telClient);
    if (!c)
    {
        printf("Client avec telephone '%s' introuvable.\n", telClient);
        return;
    }
    printf("Client : %s %s (Tel: %s)\n", c->prenom, c->nom, c->tel);
    if (c->nbcomptes == 0)
    {
        puts("Ce client n'a aucun compte.");
        return;
    }
    for (int i = 0; i < c->nbcomptes; i++)
    {
        ACCOUNT *a = rechercherCompteParNumero(c->comptes[i]);
        if (a) afficherCompte(*a);
    }
    printf("Total : %d compte(s)\n", c->nbcomptes);
}

void listerOperationsParCompte(char numeroCompte[])
{
    stripNewline(numeroCompte);
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) { puts("Aucune operation enregistree."); return; }
    OPERATION op;
    int trouve = 0;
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
    stripNewline(numeroCompte);
    stripNewline(type);
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) { puts("Aucune operation enregistree."); return; }
    OPERATION op;
    int count = 0;
    printf("Operations [%s] du compte %s\n", type, numeroCompte);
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
        printf("Aucune operation de type '%s' pour le compte %s.\n", type, numeroCompte);
    else
        printf("Total : %d operation(s)\n", count);
}

int nombreComptes()
{
    long taille = getFileSize(FILE_ACCOUNTS);
    if (taille <= 0) return 0;
    return (int)(taille / sizeof(ACCOUNT));
}

int nombreOperationsParCompte(char numeroCompte[])
{
    stripNewline(numeroCompte);
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) return 0;
    OPERATION op;
    int count = 0;
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
        if (strcmp(numeroCompte, op.account.numero) == 0)
            count++;
    fclose(f);
    return count;
}

int nombreOperationsParCompteEtType(char numeroCompte[], char type[])
{
    stripNewline(numeroCompte);
    stripNewline(type);
    FILE *f = fopen(FILE_OPERATIONS, "rb");
    if (!f) return 0;
    OPERATION op;
    int nb = 0;
    while (fread(&op, sizeof(OPERATION), 1, f) == 1)
        if (strcmp(numeroCompte, op.account.numero) == 0 &&
            strcmp(type, op.type) == 0)
            nb++;
    fclose(f);
    return nb;
}


void depot(char numeroCompte[], float amount)
{
    stripNewline(numeroCompte);
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if (acc == NULL)
    {
        printf("Compte %s introuvable.\n", numeroCompte);
        return;
    }


    if (strcmp(acc->status, "INACTIF") == 0)
    {
        printf(" Compte %s desactive. Depot impossible.\n", numeroCompte);
        return;
    }

    acc->balance += amount;
    updateAccountInFile(FILE_ACCOUNTS, *acc);

    OPERATION op;
    memset(&op, 0, sizeof(OPERATION));
    op.account       = *acc;
    op.amount        = amount;
    op.operationDate = getCurrentDateTime();
    strcpy(op.numero, generateNumeroOperation());
    strcpy(op.type, "DEPOT");
    saveOperationInFile(FILE_OPERATIONS, op);

    printf("Depot de %.2f effectue sur le compte %s. Nouveau solde : %.2f\n",
           amount, numeroCompte, acc->balance);
}

void retrait(char numeroCompte[], float montant)
{
    stripNewline(numeroCompte);
    ACCOUNT *acc = rechercherCompteParNumero(numeroCompte);
    if (acc == NULL)
    {
        printf("Compte %s introuvable.\n", numeroCompte);
        return;
    }


    if (strcmp(acc->status, "INACTIF") == 0)
    {
        printf("[ERREUR] Compte %s desactive. Retrait impossible.\n", numeroCompte);
        return;
    }

    if (acc->balance < montant)
    {
        printf("Solde insuffisant. Solde actuel : %.2f\n", acc->balance);
        return;
    }

    acc->balance -= montant;
    updateAccountInFile(FILE_ACCOUNTS, *acc);

    OPERATION op;
    memset(&op, 0, sizeof(OPERATION));
    op.account       = *acc;
    op.amount        = montant;
    op.operationDate = getCurrentDateTime();
    strcpy(op.numero, generateNumeroOperation());
    strcpy(op.type, "RETRAIT");
    saveOperationInFile(FILE_OPERATIONS, op);

    printf("Retrait de %.2f effectue sur le compte %s. Nouveau solde : %.2f\n",
           montant, numeroCompte, acc->balance);
}

void desactiverCompte(char numeroCompte[])
{
    stripNewline(numeroCompte);
    FILE *f = fopen(FILE_ACCOUNTS, "r+b");
    if (!f) { perror("desactiverCompte"); return; }

    ACCOUNT acc;
    int trouve = 0;

    while (fread(&acc, sizeof(ACCOUNT), 1, f) == 1)
    {
        if (strcmp(numeroCompte, acc.numero) == 0)
        {

            if (strcmp(acc.status, "INACTIF") == 0)
            {
                printf("Le compte %s est deja desactive.\n", numeroCompte);
                trouve = 1;
                break;
            }

            if (acc.balance > 0)
            {
                OPERATION op;
                memset(&op, 0, sizeof(OPERATION));
                op.account       = acc;
                op.amount        = acc.balance;
                op.operationDate = getCurrentDateTime();
                strcpy(op.numero, generateNumeroOperation());
                strcpy(op.type, "RETRAIT");
                saveOperationInFile(FILE_OPERATIONS, op);
                printf("Retrait automatique de %.2f effectue sur le compte %s.\n",
                       acc.balance, numeroCompte);
                acc.balance = 0;
            }


            strcpy(acc.status, "INACTIF");
            fseek(f, -(long)(sizeof(ACCOUNT)), SEEK_CUR);
            fwrite(&acc, sizeof(ACCOUNT), 1, f);
            fflush(f);

            printf(" Compte %s desactive avec succes. Statut : INACTIF\n", numeroCompte);
            trouve = 1;
            break;
        }
    }
    if (!trouve)
        printf("Compte %s introuvable.\n", numeroCompte);

    fclose(f);
}


int quitterApplication()
{
    puts("Bye Bye !");
    exit(0);
    return 0;
}


void afficherCompte(ACCOUNT acc)
{
    printf("| %-10s | %02d/%02d/%04d %02d:%02d:%02d | %-18.2f | %-29s | %-29s | %-29s |\n",
           acc.numero,
           acc.createdAt.jour, acc.createdAt.mois, acc.createdAt.annee,
           acc.createdAt.heure, acc.createdAt.minute, acc.createdAt.seconde,
           acc.balance,
           acc.owner.nom,
           acc.owner.prenom,
           acc.owner.tel);
}

void afficherOperation(OPERATION op)
{
    printf("| %-10.10s | %02d/%02d/%04d %02d:%02d:%02d | %-12.2f | %-30s | %-17s |\n",
           op.numero,
           op.operationDate.jour, op.operationDate.mois, op.operationDate.annee,
           op.operationDate.heure, op.operationDate.minute, op.operationDate.seconde,
           op.amount,
           op.account.numero,
           op.type);
}
