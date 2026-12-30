#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

typedef struct Acc_details
{
        char name[49];
        char address[100]; 
        char mob[15];
        char email[50]; 
        char Acc_type[50]; 
        char DOB[12];
        char op_date[20];
        long long int acc_number;
        int Avl_balance;
        short int Acc_pin;
        struct Acc_details *next;
} ACC;

typedef struct trac_details
{
        long long int acc_number;
        char transaction_type[20], date_time[25];
        int Avl_balance;
        int transaction_id;
        int amount;
        struct trac_details *next;
} TRAC;

void add_end(ACC **, TRAC **, long long int *, int);
void update(ACC **, TRAC **);
void Acc_del(ACC **, TRAC **);
void Acc_details(ACC **, TRAC **);
void Amount_deposite(ACC **, TRAC **);
void Amount_withdraw(ACC **, TRAC **);
void trans_history(ACC **, TRAC **);
void save_det(ACC *, TRAC *);
void Acc_print(ACC *);
void exit_menu(ACC **, TRAC **);

void pause_screen(void);
void load(ACC **, TRAC **, long long int *, int *);

int transaction_id;
long long int Acc_number;

//*******************************************************Main Manu**************************************************//

int main(void)
{
        system("clear");

        int menu_op;
        char op;
        Acc_number = 1000000000000001;
        ACC *Acc_hptr = NULL;
        TRAC *trac_hptr = NULL;
        transaction_id = 100000001;

        srand((unsigned int)time(NULL));
        load(&Acc_hptr, &trac_hptr, &Acc_number, &transaction_id);

        while (1)
        {
                printf("                  |+--------------------------------+|\n");
                printf("                  |       Banking Management Menu    |\n");
                printf("                  |----------------------------------|\n");
                printf("                  | 1. Create New Account            |\n");
                printf("                  | 2. Update Account Details        |\n");
                printf("                  | 3. Delete Account                |\n");
                printf("                  | 4. View An Account's Details     |\n");
                printf("                  | 5. Deposit Money                 |\n");
                printf("                  | 6. Withdraw Money                |\n");
                printf("                  | 7. View All Account Details      |\n");
                printf("                  | 8. Transaction History           |\n");
                printf("                  | 9. Save The Account Details      |\n");
                printf("                  | 0. Exit                          |\n");
                printf("                  |+---------------------------------|+\n");

                printf("Enter you option:-  ");
                if (scanf(" %d", &menu_op) != 1)
                {
                        while (getchar() != '\n');
                        printf("Invalid input, please give the valid input\n");
                        continue;
                }

                if ((menu_op >= 0) && (menu_op <= 9))
                {
                        switch (menu_op)
                        {
                                case 1:
                                        do {
                                                add_end(&Acc_hptr, &trac_hptr, &Acc_number, transaction_id);
                                                printf("Do you want to create another account(Y/N):- ");
                                                scanf(" %c", &op);
                                        } while ((op == 'y') || (op == 'Y'));
                                        break;
                                case 2:
                                        update(&Acc_hptr, &trac_hptr);
                                        break;
                                case 3:
                                        Acc_del(&Acc_hptr, &trac_hptr);
                                        break;
                                case 4:
                                        Acc_details(&Acc_hptr, &trac_hptr);
                                        break;
                                case 5:
                                        Amount_deposite(&Acc_hptr, &trac_hptr);
                                        break;
                                case 6:
                                        Amount_withdraw(&Acc_hptr, &trac_hptr);
                                        break;
                                case 7:
                                        Acc_print(Acc_hptr);
                                        break;
                                case 8:
                                        trans_history(&Acc_hptr, &trac_hptr);
                                        break;
                                case 9:
                                        save_det(Acc_hptr, trac_hptr);
                                        pause_screen();
                                        break;
                                case 0:
                                        exit_menu(&Acc_hptr, &trac_hptr);
                                        break;
                        }
                }
                else
                {
                        printf("Invalid option\n");
                }
        }
}

//***********************************************add_end**********************************************//

void add_end(ACC **Acc_hptr, TRAC **trac_hptr, long long int *acc_num, int id)
{
        int act;
        ACC *temp1 = malloc(sizeof(ACC));
        TRAC *temp2 = malloc(sizeof(TRAC));
        if (!temp1 || !temp2)
        {
                free(temp1);
                free(temp2);
                printf("Memory allocation failed\n");
                return;
        }
        memset(temp1, 0, sizeof(ACC));
        memset(temp2, 0, sizeof(TRAC));

        printf("Enter customer name:- ");
        scanf(" %49[^\n]", temp1->name);
        printf("Enter Residential address:- ");
        scanf(" %99[^\n]", temp1->address);
        printf("Enter contact number:- ");
        scanf(" %14s", temp1->mob);
        printf("Enter your email address:- ");
        scanf(" %49s", temp1->email);

r_act:
        printf("Select Account type\n\t1.Savings\t2.Current\n");
        if (scanf(" %d", &act) != 1 || (act != 1 && act != 2))
        {
                while (getchar() != '\n');
                printf("Invalid option\n");
                goto r_act;
        }
        if (act == 1)
                strcpy(temp1->Acc_type, "Savings");
        else
                strcpy(temp1->Acc_type, "Current");

        printf("Enter Date of Birth... DD/MM/YYYY:- ");
        scanf(" %11s", temp1->DOB);

        temp1->acc_number = *acc_num;
        temp1->Acc_pin = (short int)(1000 + rand() % 9000);

        printf("Account number is: %lld\n", temp1->acc_number);
        printf("Pin is: %04d\n", temp1->Acc_pin);
        printf("Remember the pin, don't forget it\n");

r_balance:
        printf("Add minimum opening balance is Rs.2000/- to create the account:- ");
        if (scanf(" %d", &temp1->Avl_balance) != 1 || temp1->Avl_balance < 2000)
        {
                while (getchar() != '\n');
                printf("please creadit minimum balance \n");
                goto r_balance;
        }

        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        strftime(temp1->op_date, sizeof(temp1->op_date), "%d-%m-%Y", t);
        strftime(temp2->date_time, sizeof(temp2->date_time), "%d-%m-%Y %H:%M:%S", t);

        temp2->acc_number = temp1->acc_number;
        temp2->Avl_balance = temp1->Avl_balance;
        temp2->transaction_id = id;
        strcpy(temp2->transaction_type, "Opening balance");
        temp2->amount = temp1->Avl_balance;

        temp1->next = NULL;
        if (*Acc_hptr == NULL)
        {
                *Acc_hptr = temp1;
        }
        else
        {
                ACC *last1 = *Acc_hptr;
                while (last1->next != NULL)
                        last1 = last1->next;
                last1->next = temp1;
        }

        temp2->next = NULL;
        if (*trac_hptr == NULL)
        {
                *trac_hptr = temp2;
        }
        else
        {
                TRAC *last2 = *trac_hptr;
                while (last2->next != NULL)
                        last2 = last2->next;
                last2->next = temp2;
        }

        *acc_num = (*acc_num) + 1;
        transaction_id++;
}

//***********************************************Acc_print*************************************************//

void Acc_print(ACC *Acc_hptr)
{
        ACC *temp = Acc_hptr;
        if (temp == NULL)
        {
                printf("No accounts available\n");
                pause_screen();
                return;
        }

        while (temp != NULL)
        {
                printf("**********************************************************\n");
                printf("Account number : %lld\n", temp->acc_number);
                printf("Customer name  : %s\n", temp->name);
                printf("Account type   : %s\n", temp->Acc_type);
                printf("Account Balance: %d\n", temp->Avl_balance);
                printf("Contact info   : %s\n", temp->mob);
                printf("Email Address  : %s\n", temp->email);
                printf("Address        : %s\n", temp->address);
                printf("**********************************************************\n");
                temp = temp->next;
        }
        pause_screen();
}

//*************************************************update*******************************************//

void update(ACC **Acc_hptr, TRAC **trac_hptr)
{
        (void)trac_hptr;
        ACC *temp = *Acc_hptr;
        int op, temp_pin, act_op;
        long long int temp_num;

        if (temp == NULL)
        {
                printf("No record available\n");
                pause_screen();
                return;
        }

        printf("Enter your Account number please\n");
        if (scanf(" %lld", &temp_num) != 1) { while (getchar() != '\n'); return; }

        while (temp != NULL)
        {
                if (temp->acc_number == temp_num)
                {
                        printf("Enter your four digit pin\n");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp->Acc_pin == temp_pin)
                        {
                                printf("+----------------------------------+\n");
                                printf("| Update Account Menu              |\n");
                                printf("|----------------------------------|\n");
                                printf("| 1. Update Customer Name          |\n");
                                printf("| 2. Update Address                |\n");
                                printf("| 3. Update Phone Number           |\n");
                                printf("| 4. Update Email                  |\n");
                                printf("| 5. Update Date of Birth          |\n");
                                printf("| 6. Update Account Type           |\n");
                                printf("| 0. Return to Main Menu           |\n");
                                printf("+----------------------------------+\n");
                                printf("Enter your option..\n");
                                scanf(" %d", &op);

                                switch (op)
                                {
                                        case 1:
                                                printf("present name: %s\nEnter new name: ", temp->name);
                                                scanf(" %48s[^\n]", temp->name);
                                                printf("Name updated successfully\n");
                                                break;
                                        case 2:
                                                printf("present address: %s \nEnter new address: ", temp->address);
                                                scanf(" %99s [^\n]", temp->address);
                                                printf("Address updated successfully\n");
                                                break;
                                        case 3:
                                                printf("Present phone number: %s\nEnter new phone number: ", temp->mob);
                                                scanf(" %19", temp->mob);
                                                printf("Phone number updated successfully\n");
                                                break;
                                        case 4:
                                                printf("Present E-Mail: %s\nEnter new E-Mail: ", temp->email);
                                                scanf(" %49s", temp->email);
                                                printf("E-Mail updated successfully\n");
                                                break;
                                        case 5:
                                                printf("Present DOB: %s\nEnter new DOB: ", temp->DOB);
                                                scanf(" %11s", temp->DOB);
                                                printf("DOB updated successfully\n");
                                                break;
                                        case 6:
                                                printf("Present Account type: %s\nSelect account type\n\t1.Savings\t2.Current\n", temp->Acc_type);
                                                if (scanf(" %d", &act_op) == 1 && (act_op == 1 || act_op == 2))
                                                {
                                                        strcpy(temp->Acc_type, act_op == 1 ? "Savings" : "Current");
                                                        printf("Account type successfully updated\n");
                                                }
                                                else
                                                {
                                                        printf("Invalid option\n");
                                                }
                                                break;
                                        case 0:
                                                return;
                                        default:
                                                printf("Invalid option\n");
                                                break;
                                }
                                pause_screen();
                                return;
                        }
                        else
                        {
                                printf("Authentication denied\nReturning to main menu....\n");
                                pause_screen();
                                return;
                        }
                }
                temp = temp->next;
        }

        printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//**********************************************Acc_del***********************************************//

void Acc_del(ACC **Acc_hptr, TRAC **trac_hptr)
{
        ACC *temp1 = *Acc_hptr, *prv1 = NULL;
        TRAC *temp2 = *trac_hptr, *prv2 = NULL;
        long long int temp_acc;
        int temp_pin;
        char d_op;

        if (*Acc_hptr == NULL)
        {
                printf("No record available to delete\n");
                pause_screen();
                return;
        }

        printf("Enter account number to delete \n");
        if (scanf(" %lld", &temp_acc) != 1) { while (getchar() != '\n'); return; }

        while (temp1 != NULL)
        {
                if (temp_acc == temp1->acc_number)
                {
                        printf("Enter pin\n");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp_pin == temp1->Acc_pin)
                        {
                                printf("Account Number      : %lld\n", temp1->acc_number);
                                printf("Customer Name       : %s\n", temp1->name);
                                printf("Account Type        : %s\n", temp1->Acc_type);
                                printf("Available Balance   : %d\n", temp1->Avl_balance);
                                printf("Date of Birth       : %s\n", temp1->DOB);
                                printf("Contact Number      : %s\n", temp1->mob);
                                printf("Email Address       : %s\n", temp1->email);
                                printf("Residential Address : %s\n", temp1->address);
                                printf("Account opening date: %s\n", temp1->op_date);
                                printf("Masked pin          : XXXX\n");

                                printf("do you want to delete the account(Y/N)\n");
                                scanf(" %c", &d_op);
                                if ((d_op == 'y') || (d_op == 'Y'))
                                {
                                        if (temp1 == *Acc_hptr)
                                                *Acc_hptr = temp1->next;
                                        else
                                                prv1->next = temp1->next;
                                        free(temp1);
                                        temp1 = NULL;
                                        printf("Account deleted successfully\n");
                                        break;
                                }
                                else if ((d_op == 'n') || (d_op == 'N'))
                                {
                                        printf("Account deletion cancelled, no data deleted\n");
                                        pause_screen();
                                        return;
                                }
                                else
                                {
                                        printf("Invalid option\nReturning to main menu\n");
                                        pause_screen();
                                        return;
                                }
                        }
                        else
                        {
                                printf("Authentication denied\n");
                                pause_screen();
                                return;
                        }
                }
                prv1 = temp1;
                temp1 = temp1->next;
        }

        while (temp2 != NULL)
        {
                if (temp_acc == temp2->acc_number)
                {
                        TRAC *del = temp2;
                        if (temp2 == *trac_hptr)
                                *trac_hptr = temp2->next;
                        else
                                prv2->next = temp2->next;
                        temp2 = del->next;
                        free(del);
                }
                else
                {
                        prv2 = temp2;
                        temp2 = temp2->next;
                }
        }

        if (temp1 == NULL && prv1 != NULL)
                printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//*********************************************************Acc_details**********************************//
void Acc_details(ACC **Acc_hptr, TRAC **trac_hptr)
{
        (void)trac_hptr;
        ACC *temp1 = *Acc_hptr;
        long long int temp_num;
        int temp_pin; 

        if (*Acc_hptr == NULL)
        {
                printf("No accounts available to print\n");
                pause_screen();
                return;
        }

        printf("Enter account number please:- ");
        if (scanf(" %lld", &temp_num) != 1) { while (getchar() != '\n'); return; }

        while (temp1 != NULL)
        {
                if (temp_num == temp1->acc_number)
                {
                        printf("Enter pin\n");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp_pin == temp1->Acc_pin)
                        {
                                printf("Account Number      : %lld\n", temp1->acc_number);
                                printf("Customer Name       : %s\n", temp1->name);
                                printf("Account Type        : %s\n", temp1->Acc_type);
                                printf("Available Balance   : %d\n", temp1->Avl_balance);
                                printf("Date of Birth       : %s\n", temp1->DOB);
                                printf("Contact Number      : %s\n", temp1->mob);
                                printf("Email Address       : %s\n", temp1->email);
                                printf("Residential Address : %s\n", temp1->address);
                                printf("Account opening date: %s\n", temp1->op_date);
                                printf("Masked pin          : XXXX\n");
                                pause_screen();
                                return;
                        }
                        else
                        {
                                printf("Authentication denied\nReturning to main menu\n");
                                pause_screen();
                                return;
                        }
                }
                temp1 = temp1->next;
        }

        printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//*****************************************************Amount_deposite************************************//

void Amount_deposite(ACC **Acc_hptr, TRAC **trac_hptr)
{
        ACC *temp1 = *Acc_hptr;
        int money, temp_pin;
        long long int temp_num;

        if (*Acc_hptr == NULL)
        {
                printf("No accounts available to deposit money\nCreate a new account to deposit money\n");
                pause_screen();
                return;
        }

        printf("Enter Account number please:- ");
        if (scanf(" %lld", &temp_num) != 1) { while (getchar() != '\n'); return; }

        while (temp1 != NULL)
        {
                if (temp_num == temp1->acc_number)
                {
                        printf("Enter pin\n");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp_pin == temp1->Acc_pin)
                        {
money:
                                printf("Enter deposit amount\n");
                                if (scanf(" %d", &money) != 1 || money <= 0)
                                {
                                        while (getchar() != '\n');
                                        printf("Invalid amount\nRe-enter the amount\n");
                                        goto money;
                                }

                                printf("Amount deposited successfully\n");
                                printf("    Particulars         Amount\n");
                                printf("Existing Balance        %d\n", temp1->Avl_balance);
                                printf("Deposit Amount          %d\n", money);
                                temp1->Avl_balance += money;
                                printf("New Balance             %d\n", temp1->Avl_balance);

                                TRAC *temp2 = malloc(sizeof(TRAC));
                                if (temp2)
                                {
                                        memset(temp2, 0, sizeof(TRAC));
                                        temp2->acc_number = temp1->acc_number;
                                        strcpy(temp2->transaction_type, "Deposit");
                                        temp2->Avl_balance = temp1->Avl_balance;
                                        temp2->transaction_id = transaction_id++;
                                        temp2->amount = money;
                                        time_t now = time(NULL);
                                        struct tm *t = localtime(&now);
                                        strftime(temp2->date_time, sizeof(temp2->date_time), "%d-%m-%Y %H:%M:%S", t);
                                        temp2->next = NULL;

                                        if (*trac_hptr == NULL)
                                                *trac_hptr = temp2;
                                        else
                                        {
                                                TRAC *last = *trac_hptr;
                                                while (last->next != NULL)
                                                        last = last->next;
                                                last->next = temp2;
                                        }
                                }

                                pause_screen();
                                return;
                        }
                        else
                        {
                                printf("Authentication denied\nReturning to the main menu\n");
                                pause_screen();
                                return;
                        }
                }
                temp1 = temp1->next;
        }

        printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//*************************************************Amount_withdraw***************************************//

void Amount_withdraw(ACC **Acc_hptr, TRAC **trac_hptr)
{
        ACC *temp1 = *Acc_hptr;
        long long int temp_num;
        int temp_pin, money;

        if (*Acc_hptr == NULL)
        {
                printf("No accounts found\n");
                pause_screen();
                return;
        }

        printf("Enter account number please:- ");
        if (scanf(" %lld", &temp_num) != 1) { while (getchar() != '\n'); return; }

        while (temp1 != NULL)
        {
                if (temp_num == temp1->acc_number)
                {
                        printf("Enter your 4 digit pin:-");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp_pin == temp1->Acc_pin)
                        {
r_money:
                                printf("Enter amount to withdraw:- ");
                                if (scanf(" %d", &money) != 1 || money <= 0)
                                {
                                        while (getchar() != '\n');
                                        printf("Invalid amount\nRe-enter the amount\n");
                                        goto r_money;
                                }

                                if (money <= temp1->Avl_balance)
                                {
                                        printf("Withdraw successfully completed\n");
                                        printf("    Particulars         Amount\n");
                                        printf("Existing Balance        %d\n", temp1->Avl_balance);
                                        printf("Withdrawal Amount       %d\n", money);
                                        temp1->Avl_balance -= money;
                                        printf("Remaining balance       %d\n", temp1->Avl_balance);

                                        TRAC *temp2 = malloc(sizeof(TRAC));
                                        if (temp2)
                                        {
                                                memset(temp2, 0, sizeof(TRAC));
                                                temp2->acc_number = temp1->acc_number;
                                                strcpy(temp2->transaction_type, "Withdraw");
                                                temp2->Avl_balance = temp1->Avl_balance;
                                                temp2->transaction_id = transaction_id++;
                                                temp2->amount = money;
                                                time_t now = time(NULL);
                                                struct tm *t = localtime(&now);
                                                strftime(temp2->date_time, sizeof(temp2->date_time), "%d-%m-%Y %H:%M:%S", t);
                                                temp2->next = NULL;

                                                if (*trac_hptr == NULL)
                                                        *trac_hptr = temp2;
                                                else
                                                {
                                                        TRAC *last = *trac_hptr;
                                                        while (last->next != NULL)
                                                                last = last->next;
                                                        last->next = temp2;
                                                }
                                        }

                                        pause_screen();
                                        return;
                                }
                                else
                                {
                                        printf("Insufficient balance\n");
                                        pause_screen();
                                        return;
                                }
                        }
                        else
                        {
                                printf("Authentication denied\nReturning to main menu..\n");
                                pause_screen();
                                return;
                        }
                }
                temp1 = temp1->next;
        }

        printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//**************************************************trans_history***************************************//

void trans_history(ACC **Acc_hptr, TRAC **trac_hptr)
{
        ACC *temp1 = *Acc_hptr;
        TRAC *temp2 = *trac_hptr;
        long long int temp_num;
        int temp_pin;

        if (*Acc_hptr == NULL)
        {
                printf("No Accounts available\n");
                pause_screen();
                return;
        }

        printf("Enter Account number\n");
        if (scanf(" %lld", &temp_num) != 1) { while (getchar() != '\n'); return; }

        while (temp1 != NULL)
        {
                if (temp1->acc_number == temp_num)
                {
                        printf("Enter pin\n");
                        if (scanf(" %d", &temp_pin) != 1) { while (getchar() != '\n'); return; }

                        if (temp_pin == temp1->Acc_pin)
                        {
                                printf("%-16s %-17s %-9s %-9s %-20s\n",
                                       "Transaction ID", "Type", "Amount", "Balance", "Date & Time");
                                while (temp2 != NULL)
                                {
                                        if (temp2->acc_number == temp_num)
                                                printf("%-16d %-17s %-9d %-9d %-20s\n",
                                                       temp2->transaction_id, temp2->transaction_type,
                                                       temp2->amount, temp2->Avl_balance, temp2->date_time);
                                        temp2 = temp2->next;
                                }
                                pause_screen();
                                return;
                        }
                        else
                        {
                                printf("Authentication denied\nReturning to main menu\n");
                                pause_screen();
                                return;
                        }
                }
                temp1 = temp1->next;
        }

        printf("Account not found\nReturning to main menu\n");
        pause_screen();
}

//********************************************************save_det******************************************//

void save_det(ACC *Acc_hptr, TRAC *trac_hptr)
{
        ACC *p1 = Acc_hptr;
        TRAC *p2 = trac_hptr;

        if (p1 == NULL)
        {
                remove("customersDetails.dat");
                printf("No data is available to store\n");
                return;
        }

        int acc_count = 0, trans_count = 0;
        FILE *fp = fopen("customersDetails.dat", "wb");
        if (fp == NULL)
        {
                printf("FILE not opened\n");
                return;
        }

        fwrite("accounts", sizeof(char), 8, fp);
        while (p1 != NULL) { acc_count++; p1 = p1->next; }
        fwrite(&acc_count, sizeof(int), 1, fp);
        p1 = Acc_hptr;
        while (p1 != NULL)
        {
                ACC copy = *p1;
                copy.next = NULL;
                fwrite(&copy, sizeof(ACC), 1, fp);
                p1 = p1->next;
        }

        fwrite("transactions", sizeof(char), 12, fp);
        while (p2 != NULL) { trans_count++; p2 = p2->next; }
        fwrite(&trans_count, sizeof(int), 1, fp);
        p2 = trac_hptr;
        while (p2 != NULL)
        {
                TRAC copy = *p2;
                copy.next = NULL;
                fwrite(&copy, sizeof(TRAC), 1, fp);
                p2 = p2->next;
        }

        fclose(fp);
}

//***********************************************load************************************************//

void load(ACC **Acc_hptr, TRAC **trac_hptr, long long int *acc_num, int *t_id)
{
        FILE *fp = fopen("customersDetails.dat", "rb");
        if (fp == NULL)
                return;

        char key1[9] = {0};
        if (fread(key1, sizeof(char), 8, fp) != 8 || strcmp(key1, "accounts") != 0)
        {
                printf("file corrupted / Wrong file\n");
                fclose(fp);
                return;
        }

        int acc_count = 0;
        if (fread(&acc_count, sizeof(int), 1, fp) != 1) { fclose(fp); return; }

        for (int i = 0; i < acc_count; i++)
        {
                ACC *temp = malloc(sizeof(ACC));
                if (!temp || fread(temp, sizeof(ACC), 1, fp) != 1) { free(temp); break; }
                temp->next = NULL;
                *acc_num = temp->acc_number + 1;
                if (*Acc_hptr == NULL)
                        *Acc_hptr = temp;
                else
                {
                        ACC *last1 = *Acc_hptr;
                        while (last1->next != NULL)
                                last1 = last1->next;
                        last1->next = temp;
                }
        }

        int t_count = 0;
        char key2[13] = {0};
        if (fread(key2, sizeof(char), 12, fp) != 12 || strcmp(key2, "transactions") != 0)
        {
                printf("file corrupted / Wrong file\n");
                fclose(fp);
                return;
        }
        if (fread(&t_count, sizeof(int), 1, fp) != 1) { fclose(fp); return; }

        for (int i = 0; i < t_count; i++)
        {
                TRAC *temp = malloc(sizeof(TRAC));
                if (!temp || fread(temp, sizeof(TRAC), 1, fp) != 1) { free(temp); break; }
                temp->next = NULL;
                *t_id = temp->transaction_id + 1;
                if (*trac_hptr == NULL)
                        *trac_hptr = temp;
                else
                {
                        TRAC *last2 = *trac_hptr;
                        while (last2->next != NULL)
                                last2 = last2->next;
                        last2->next = temp;
                }
        }

        fclose(fp);
}

//******************************************************exit_menu*******************************************//

void exit_menu(ACC **Acc_hptr, TRAC **trac_hptr)
{
        while (1)
        {
                char op;
                printf("Do you want to exit(Y/N)\n");
                scanf(" %c", &op);
                if ((op == 'y') || (op == 'Y'))
                {
                        save_det(*Acc_hptr, *trac_hptr);
                        exit(0);
                }
                else if ((op == 'n') || (op == 'N'))
                {
                        printf("Returning to main menu\n");
                        return;
                }
                else
                {
                        printf("Invalid option\n");
                }
        }
}

//***************************************************pause_screen**************************************//

void pause_screen(void)
{
        while (getchar() != '\n');
        printf("Press Enter to continue.....");
        fflush(stdout);
        while (getchar() != '\n');
}
