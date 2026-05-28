#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//----------------------------------------------------------
// COLORS (UI)
//----------------------------------------------------------
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[37m"

//----------------------------------------------------------
// STRUCTURE FOR ACCOUNT
//----------------------------------------------------------
typedef struct {
    int accountNo;
    char name[50];
    char phone[20];
    char address[100];
    char password[20];
    float balance;
} Account;

//----------------------------------------------------------
#define ACC_FILE "accounts.dat"

//----------------------------------------------------------
// FUNCTION DECLARATIONS
//----------------------------------------------------------
void header(const char *title);
void menu();
void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void updateAccount();
void deleteAccount();
int accountExists(int acc);
int authenticate(int acc, char *password);
void writeLog(int acc, char *msg);
void transactionHistory(int acc);
void viewAccount();  // NEW FUNCTION ADDED

//----------------------------------------------------------
int main() {
    menu();
    return 0;
}

//----------------------------------------------------------
// HEADER UI
//----------------------------------------------------------
void header(const char *title) {
    system("clear"); 
    printf(BLUE "┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n" RESET);
    printf(BLUE "┃" RESET " %-53s" BLUE " ┃\n" RESET, title);
    printf(BLUE "┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n" RESET);
}

//----------------------------------------------------------
// MAIN MENU UI (UPDATED FOR VIEW ACCOUNT)
//----------------------------------------------------------
void menu() {
    int choice;

    while(1) {
        header("BANK MANAGEMENT SYSTEM");

        printf(CYAN "┌───────────────────────────────────────────┐\n" RESET);
        printf(CYAN "│" RESET " 1. Create New Account                     " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 2. Deposit Money                           " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 3. Withdraw Money                          " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 4. View Account Details                    " CYAN "│\n" RESET);  // NEW OPTION
        printf(CYAN "│" RESET " 5. Check Balance                           " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 6. Update Account Details                  " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 7. Delete Account                          " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 8. View Transaction History                " CYAN "│\n" RESET);
        printf(CYAN "│" RESET " 9. Exit                                    " CYAN "│\n" RESET);
        printf(CYAN "└───────────────────────────────────────────┘\n" RESET);

        printf(YELLOW "Enter your choice: " RESET);
        scanf("%d", &choice);

        switch(choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: viewAccount(); break;  // NEW FUNCTION HANDLER
            case 5: checkBalance(); break;
            case 6: updateAccount(); break;
            case 7: deleteAccount(); break;
            case 8: {
                int acc;
                printf("Enter Account Number: ");
                scanf("%d", &acc);
                transactionHistory(acc);
                break;
            }
            case 9:
                header("Exiting System...");
                exit(0);
            default:
                printf(RED "Invalid choice! Try again.\n" RESET);
        }

        printf(YELLOW "\nPress Enter to continue..." RESET);
        getchar();
        getchar();
    }
}

//----------------------------------------------------------
// CREATE ACCOUNT
//----------------------------------------------------------
void createAccount() {
    header("CREATE NEW ACCOUNT");

    Account acc;
    FILE *fp = fopen(ACC_FILE, "ab");

    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNo);

    if(accountExists(acc.accountNo)) {
        printf(RED "Account number already exists.\n" RESET);
        fclose(fp);
        return;
    }

    printf("Enter Name: ");
    getchar();
    fgets(acc.name, 50, stdin);

    printf("Enter Phone: ");
    fgets(acc.phone, 20, stdin);

    printf("Enter Address: ");
    fgets(acc.address, 100, stdin);

    printf("Create Password: ");
    fgets(acc.password, 20, stdin);

    acc.balance = 0;

    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);

    printf(GREEN "\nAccount created successfully.\n" RESET);
}

//----------------------------------------------------------
// ACCOUNT EXISTS CHECK
//----------------------------------------------------------
int accountExists(int acc) {
    FILE *fp = fopen(ACC_FILE, "rb");
    if(!fp) return 0;

    Account a;
    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo == acc) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

//----------------------------------------------------------
// AUTHENTICATE USER
//----------------------------------------------------------
int authenticate(int acc, char *password) {
    FILE *fp = fopen(ACC_FILE, "rb");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo == acc && strcmp(a.password, password) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

//----------------------------------------------------------
// DEPOSIT MONEY
//----------------------------------------------------------
void depositMoney() {
    header("DEPOSIT MONEY");

    int accNo;
    float amount;
    char password[20];

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    if(!accountExists(accNo)) {
        printf(RED "Account does not exist.\n" RESET);
        return;
    }

    printf("Enter Password: ");
    getchar();
    fgets(password, 20, stdin);

    if(!authenticate(accNo, password)) {
        printf(RED "Invalid password.\n" RESET);
        return;
    }

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    FILE *fp = fopen(ACC_FILE, "rb+");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo == accNo) {

            a.balance += amount;
            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, fp);

            char logMsg[100];
            sprintf(logMsg, "Deposited %.2f", amount);
            writeLog(accNo, logMsg);

            printf(GREEN "\nDeposit successful.\n" RESET);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
}

//----------------------------------------------------------
// WITHDRAW MONEY
//----------------------------------------------------------
void withdrawMoney() {
    header("WITHDRAW MONEY");

    int accNo;
    float amount;
    char password[20];

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Password: ");
    getchar();
    fgets(password, 20, stdin);

    if(!authenticate(accNo, password)) {
        printf(RED "Invalid password.\n" RESET);
        return;
    }

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    FILE *fp = fopen(ACC_FILE, "rb+");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo == accNo) {

            if(a.balance < amount) {
                printf(RED "Insufficient Balance.\n" RESET);
                fclose(fp);
                return;
            }

            a.balance -= amount;
            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, fp);

            char logMsg[100];
            sprintf(logMsg, "Withdrawn %.2f", amount);
            writeLog(accNo, logMsg);

            printf(GREEN "\nWithdrawal successful.\n" RESET);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
}

//----------------------------------------------------------
// CHECK BALANCE
//----------------------------------------------------------
void checkBalance() {
    header("CHECK BALANCE");

    int accNo;
    char password[20];

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Password: ");
    getchar();
    fgets(password, 20, stdin);

    if(!authenticate(accNo, password)) {
        printf(RED "Invalid password.\n" RESET);
        return;
    }

    FILE *fp = fopen(ACC_FILE, "rb");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo == accNo) {
            printf(GREEN "\nCurrent Balance: %.2f\n" RESET, a.balance);
            writeLog(accNo, "Checked Balance");
            fclose(fp);
            return;
        }
    }
    fclose(fp);
}

//----------------------------------------------------------
// UPDATE ACCOUNT
//----------------------------------------------------------
void updateAccount() {
    header("UPDATE ACCOUNT DETAILS");

    int accNo;
    char password[20];

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Password: ");
    getchar();
    fgets(password, 20, stdin);

    if(!authenticate(accNo, password))
     {
        printf(RED "Invalid password.\n" RESET);
        return;
    }

    FILE *fp = fopen(ACC_FILE, "rb+");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {

        if(a.accountNo == accNo) {

            printf("New Phone: ");
            fgets(a.phone, 20, stdin);

            printf("New Address: ");
            fgets(a.address, 100, stdin);

            printf("New Password: ");
            fgets(a.password, 20, stdin);

            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(&a, sizeof(Account), 1, fp);

            writeLog(accNo, "Updated Account Details");

            printf(GREEN "\nAccount updated successfully.\n" RESET);
            fclose(fp);
            return;
        }
    }
    fclose(fp);
}

//----------------------------------------------------------
// DELETE ACCOUNT
//----------------------------------------------------------
void deleteAccount() {
    header("DELETE ACCOUNT");

    int accNo;
    char password[20];

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Password: ");
    getchar();
    fgets(password, 20, stdin);

    if(!authenticate(accNo, password)) {
        printf(RED "Invalid password.\n" RESET);
        return;
    }

    FILE *fp = fopen(ACC_FILE, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    Account a;

    while(fread(&a, sizeof(Account), 1, fp)) {
        if(a.accountNo != accNo) {
            fwrite(&a, sizeof(Account), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(ACC_FILE);
    rename("temp.dat", ACC_FILE);

    printf(GREEN "Account deleted successfully.\n" RESET);
}

//----------------------------------------------------------
// WRITE TRANSACTION LOG
//----------------------------------------------------------
void writeLog(int acc, char *msg) {
    char filename[30];
    sprintf(filename, "%d.log", acc);

    FILE *fp = fopen(filename, "a");
    time_t t = time(NULL);

    fprintf(fp, "[%s] %s\n", strtok(ctime(&t), "\n"), msg);
    fclose(fp);
}

//----------------------------------------------------------
// SHOW TRANSACTION HISTORY
//----------------------------------------------------------
void transactionHistory(int acc) {
    header("TRANSACTION HISTORY");

    char filename[30];
    sprintf(filename, "%d.log", acc);

    FILE *fp = fopen(filename, "r");
    if(!fp) {
        printf(RED "No transaction history available.\n" RESET);
        return;
    }

    char line[200];
    while(fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);
}

//----------------------------------------------------------
// ✅ VIEW ACCOUNT DETAILS (NEW FEATURE)
//----------------------------------------------------------
void viewAccount() {
    header("VIEW ACCOUNT DETAILS");

    int accNo;
    char name[50];
    char password[20];
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Account Holder Name: ");
    getchar();
    fgets(name, 50, stdin);

    printf("Enter Password: ");
    fgets(password, 20, stdin);

    FILE *fp = fopen(ACC_FILE, "rb");
    if (!fp) {
        printf(RED "No accounts found.\n" RESET);
        return;
    }

    Account a;

    while (fread(&a, sizeof(Account), 1, fp)) {
        if (a.accountNo == accNo &&
            strcmp(a.password, password) == 0 &&
            strcmp(a.name, name) == 0) {

            found = 1;

            header("ACCOUNT DETAILS");

            printf(GREEN "Account Number : %d\n" RESET, a.accountNo);
            printf(GREEN "Name           : %s" RESET, a.name);
            printf(GREEN "Phone Number   : %s" RESET, a.phone);
            printf(GREEN "Address        : %s" RESET, a.address);
            printf(GREEN "Balance        : %.2f\n" RESET, a.balance);

            writeLog(accNo, "Viewed Account Details");

            break;
        }
    }

    fclose(fp);

    if(!found) {
        printf(RED "\nNo matching account found OR wrong credentials.\n" RESET);
    }
}   