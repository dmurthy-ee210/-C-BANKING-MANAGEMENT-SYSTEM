# C_Banking_Management_System

**Banking Management System using C language and Singly Linked Lists.**

## 1. What This Project Is

A menu-driven, console-based Banking Management System written in C. It runs in a terminal window and allows users to create and manage bank accounts.

The C Banking Management System is a simple console application developed using the C programming language. It is designed to perform basic banking operations through a menu-driven interface.

The program uses **Singly Linked Lists** to store customer account details and transaction records. Each account contains customer information, account number, account type, PIN, and account balance.

Account numbers and four-digit PINs are generated automatically when a new account is created. The application also uses file handling to preserve account information and transaction history between program executions.

## 2. What Can This Program Do?

- Create new bank accounts with customer details.
- Automatically generate a unique 16-digit account number.
- Automatically generate a random four-digit account PIN.
- Maintain a minimum opening balance of `2000`.
- Update customer name, address, phone number, email, date of birth, and account type.
- Delete an existing account after PIN verification and confirmation.
- View individual account details using account number and PIN.
- Deposit money into an account.
- Withdraw money from an account after checking the available balance.
- Display all registered customer accounts.
- Maintain transaction history for deposits and withdrawals.
- Save account details and transaction records in a binary file.
- Load previously saved information when the program starts.

## 3. Understanding the Main Menu

Each customer account stores personal information, account details, and the current balance. Previously saved account records and transaction details are loaded automatically when the program starts.

```text
====================================
       BANKING MANAGEMENT SYSTEM
====================================
1. Create New Account
2. Update Account Details
3. Delete Account
4. View An Account's Details
5. Deposit Money
6. Withdraw Money
7. View All Account Details
8. Transaction History
9. Save The Account Details
0. Exit
------------------------------------
Enter your choice:
```

### A. Creating a New Account

The Create New Account option is used to register a new customer.

The program collects the following information:

- Customer name.
- Residential address.
- Phone number.
- Email address.
- Account type.
- Date of birth.
- Initial account balance.

After entering the required information:

- The program automatically generates a 16-digit account number.
- A random four-digit PIN is generated automatically.
- The account opening date is recorded.
- The account is added to the linked list.
- The generated account number and PIN are displayed to the customer.

**Note:** The minimum opening balance required to create an account is `2000`.

The system supports two types of accounts:

1. Savings Account
2. Current Account

### B. Updating Account Details

The Update Account Details option allows an existing customer to modify their registered information.

The customer must enter the account number and PIN before accessing the update menu.

```text
----------------------------------
       UPDATE ACCOUNT MENU
----------------------------------
1. Update Name
2. Update Address
3. Update Phone Number
4. Update Email
5. Update Date of Birth
6. Update Account Type
0. Return to Main Menu
----------------------------------
```

The available modification options are:

**Update Name:** Changes the registered customer name.

**Update Address:** Modifies the customer's residential address.

**Update Phone Number:** Updates the registered contact number.

**Update Email:** Changes the registered email address.

**Update Date of Birth:** Modifies the customer's date of birth.

**Update Account Type:** Allows the customer to select either Savings Account or Current Account.

**Return to Main Menu:** Choose `0` to leave the update menu.

### C. Deleting an Account

The Delete Account option allows an existing customer account to be removed from the system.

The program asks for:

- Account number.
- Four-digit account PIN.

If the entered details are correct, the program displays the account information and asks for confirmation before deleting it.

**Account Deletion Process:**

1. Enter the account number.
2. Enter the account PIN.
3. The program verifies the account details.
4. The account information is displayed.
5. The program asks for confirmation.
6. After confirmation, the account is deleted.

The associated transaction history is also removed when the account is deleted.

### D. Viewing an Account's Details

The View Account Details option displays the information of a particular customer.

The customer must provide the correct account number and PIN.

The following information is displayed:

- Account number.
- Customer name.
- Account type.
- Available balance.
- Date of birth.
- Phone number.
- Email address.
- Residential address.
- Account opening date.
- Masked account PIN.

**Note:** The PIN is displayed as `****` instead of showing the actual PIN.

### E. Depositing Money

The Deposit Money option allows customers to add money to their bank account.

**Deposit Process:**

1. Enter the account number.
2. Enter the account PIN.
3. Enter the amount to deposit.
4. The program verifies the account details.
5. The deposit amount is added to the existing balance.
6. The updated balance is displayed.
7. The transaction is recorded in the transaction history.

**Validation:**

- The deposit amount must be greater than zero.
- Invalid amounts are rejected.
- The account balance is updated after a successful deposit.

### F. Withdrawing Money

The Withdraw Money option allows customers to withdraw money from their bank account.

**Withdrawal Process:**

1. Enter the account number.
2. Enter the account PIN.
3. Enter the withdrawal amount.
4. The program checks the available balance.
5. If sufficient balance is available, the amount is deducted.
6. The remaining balance is displayed.
7. The transaction is recorded in the transaction history.

**Validation:**

- The withdrawal amount must be greater than zero.
- The withdrawal amount must not exceed the available balance.
- If the available balance is insufficient, the withdrawal is rejected.

### G. Viewing All Account Details

The View All Account Details option displays all customer accounts registered in the system.

The following information is displayed:

- Account number.
- Customer name.
- Account type.
- Account balance.
- Phone number.

The program displays all available accounts by traversing the account linked list.

If no accounts are available, the program displays a message indicating that no records are found.

**Note:** This is an administrative-style viewing feature intended for the project demonstration.

### H. Viewing Transaction History

The Transaction History option allows customers to view their previous deposit and withdrawal records.

The customer must enter the correct account number and PIN.

Each transaction contains the following information:

- Transaction ID.
- Transaction type.
- Transaction amount.
- Balance after the transaction.
- Date and time of the transaction.

**Example:**

| Transaction ID | Type | Amount | Balance |
|:--------------:|:-----|-------:|--------:|
| 100000001 | Deposit | 2000 | 2000 |
| 100000002 | Deposit | 1500 | 3500 |
| 100000003 | Withdrawal | 1000 | 2500 |

The transaction history helps customers understand their previous banking activities and balance changes.

If no transactions are available for the selected account, the program displays a suitable message.

## 4. Saving and Exiting the Application

### Saving Account Information

The Save The Account Details option stores customer account information and transaction records in a binary file named:

`customersDetails.dat`

The following information is saved:

- Customer details.
- Account numbers.
- Account PINs.
- Account types.
- Account balances.
- Account opening dates.
- Transaction details.
- Transaction dates and times.

The saved information can be loaded again when the application is restarted.

This helps maintain customer records without entering the information again every time the program runs.

### Exit Application

The Exit option saves the current account information before closing the application.

**Exit Process:**

1. Select `0` from the main menu.
2. The program automatically saves the available account information.
3. An exit message is displayed.
4. The application terminates.

## 5. Account Types

The system supports two account categories.

### Savings Account

A Savings Account is generally used by individuals to save money and manage personal finances.

Features:

- Maintains customer savings.
- Allows deposits.
- Allows withdrawals.
- Maintains account balance.
- Provides transaction history.

### Current Account

A Current Account is generally designed for frequent financial transactions and business-related banking activities.

Features:

- Supports regular deposits.
- Supports withdrawals.
- Maintains account balance.
- Provides transaction information.

**Note:** This project uses Savings and Current accounts for classification. Separate interest calculations and special account-specific banking rules are not implemented.

## 6. Customer Authentication

The system uses a four-digit PIN for customer authentication.

**Authentication Process:**

1. The customer enters the account number.
2. The customer enters the four-digit PIN.
3. The program verifies the entered information.
4. If both details are correct, the requested operation is permitted.
5. If the details are incorrect, access is denied.

The following operations require account authentication:

- Update Account Details.
- Delete Account.
- View Account Details.
- Deposit Money.
- Withdraw Money.
- Transaction History.

The PIN is displayed after account creation and masked when viewing ordinary account details.

## 7. Data Management

The application uses two singly linked lists to maintain information.

### Account Linked List

The account linked list stores customer account information.

Each account node contains:

- Account number.
- Customer name.
- Residential address.
- Phone number.
- Email address.
- Account type.
- Date of birth.
- Account opening date.
- Account PIN.
- Account balance.
- Pointer to the next account node.

### Transaction Linked List

The transaction linked list stores banking transaction information.

Each transaction node contains:

- Account number.
- Transaction ID.
- Transaction type.
- Transaction amount.
- Balance after transaction.
- Transaction date and time.
- Pointer to the next transaction node.

### File Handling

The application uses binary file handling to save and retrieve customer information.

The file used by the program is:

`customersDetails.dat`

The `saveData()` function stores the account and transaction information, while the `loadData()` function retrieves previously saved records when the application starts.



**Note:** This is an educational project developed to demonstrate basic C programming and data structure concepts. It is not intended for real banking or financial transactions.
