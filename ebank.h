
#define MAX_ACCOUNTS_PER_CLIENT 20
typedef struct
{
    int jour;
    int mois;
    int annee;
    int heure;
    int minute;
    int seconde;
} DATETIME;

typedef struct
{
    char prenom[50];
    char nom[50];
    char tel[20];
    char numero[20];
   char comptes[MAX_ACCOUNTS_PER_CLIENT][45];
    int nbcomptes;
} CUSTOMER;

typedef struct
{
    char numero[45];
    CUSTOMER owner;//nlever et mettre client owner[50]
    float balance;
    char status[10];
    DATETIME createdAt;
} ACCOUNT;


typedef struct
{
    char numero[45];
    char type[50];
    float amount;
    ACCOUNT account;
    DATETIME operationDate;
} OPERATION;

DATETIME getCurrentDateTime();//date et heure du system
void afficherDateTime(DATETIME dt);
char *generateNumeroCompte();
char *generateNumeroCLIENT();
char *generateNumeroOperation();
void creerCompte();
void creerClient();
void listerComptes();
void listerComptesDuClient(char numeroClient[]);
ACCOUNT *rechercherCompteParNumero(char[]);
CUSTOMER *rechercheParTelephone(char[]);
void depot(char[], float);
void retrait(char numeroCompte[], float montant);
void listerOperations();
void listerOperationsParCompte(char numeroCompte[]);
void listerOperationsParType(char numeroCompte[], char type[]);
void desactiverCompte(char numeroCompte[]);
int nombreComptes();
int nombreOperationsParCompte(char numeroCompte[]);
int nombreOperationsParCompteEtType(char numeroCompte[], char type[]);
int quitterApplication();
//qspects technique
long getFileSize(char[]);
void saveAccountInFile(char[], ACCOUNT);
void saveOperationInFile(char[], OPERATION);
void saveCustomerInFile(char[], CUSTOMER);
void updateAccountInFile(char[], ACCOUNT);
void updateCustomerInFile(char[], CUSTOMER);
void afficherCompte(ACCOUNT);
void afficherOperation(OPERATION);
