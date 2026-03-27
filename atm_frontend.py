import json

def load_accounts():
    """Load accounts from the JSON file."""
    try:
        with open('accounts.json', 'r') as f:
            return [json.loads(line) for line in f]
    except FileNotFoundError:
        return []

def save_accounts(accounts):
    """Save accounts to the JSON file."""
    with open('accounts.json', 'w') as f:
        for account in accounts:
            f.write(json.dumps(account) + '\n')

def add_account(accounts):
    """Add a new account."""
    name = input("Enter Name: ")
    acc_number = input("Enter Account Number: ")
    acc_type = input("Enter Account Type: ")
    balance = float(input("Enter Balance: "))

    account = {
        'name': name,
        'acc_number': acc_number,
        'acc_type': acc_type,
        'balance': balance,
        'transactions': []
    }
    
    accounts.append(account)
    save_accounts(accounts)
    print("Account added successfully!")

def show_all_accounts(accounts):
    """Show all accounts."""
    if not accounts:
        print("No accounts found.")
        return
    for account in accounts:
        print(f"Name: {account['name']}, Acc No: {account['acc_number']}, Type: {account['acc_type']}, Balance: ${account['balance']}")

def search_account(accounts):
    """Search for an account by name."""
    name = input("Enter the account name to search: ")
    found = False
    for account in accounts:
        if account['name'].lower() == name.lower():
            print(f"Found Account - Name: {account['name']}, Acc No: {account['acc_number']}, Type: {account['acc_type']}, Balance: ${account['balance']}")
            found = True
            break
    if not found:
        print("Account not found.")

def deposit_money(accounts):
    """Deposit money into an account."""
    acc_number = input("Enter Account Number to deposit into: ")
    
    for account in accounts:
        if account['acc_number'] == acc_number:
            amount = float(input("Enter amount to deposit: $"))
            if amount <= 0:
                print("Invalid deposit amount.")
                return
            
            account['balance'] += amount
            account['transactions'].append(f"Deposited ${amount}")
            save_accounts(accounts)
            print(f"${amount} deposited successfully.")
            return
    
    print("Account not found.")

def withdraw_money(accounts):
    """Withdraw money from an account."""
    acc_number = input("Enter Account Number to withdraw from: ")
    
    for account in accounts:
        if account['acc_number'] == acc_number:
            amount = float(input("Enter amount to withdraw: $"))
            if amount <= 0 or amount > account['balance']:
                print("Invalid withdrawal amount.")
                return
            
            account['balance'] -= amount
            account['transactions'].append(f"Withdrawn ${amount}")
            save_accounts(accounts)
            print(f"${amount} withdrawn successfully.")
            return
    
    print("Account not found.")

def view_transactions(accounts):
    """View transaction history for an account."""
    acc_number = input("Enter Account Number to view transactions: ")
    
    for account in accounts:
        if account['acc_number'] == acc_number:
            print(f"Transaction History for Account No {acc_number}:")
            for transaction in account['transactions']:
                print(transaction)
            return
    
    print("Account not found.")

def main():
    """Main function to run the ATM Management System."""
    accounts = load_accounts()

    while True:
        print("\nATM Management System - Python Frontend")
        print("1. Add Account")
        print("2. Show All Accounts")
        print("3. Search by Account Name")
        print("4. Deposit Money")
        print("5. Withdraw Money")
        print("6. View Transaction History")
        print("7. Exit")
        
        choice = input("Enter your choice: ")
        
        if choice == '1':
            add_account(accounts)
        elif choice == '2':
            show_all_accounts(accounts)
        elif choice == '3':
            search_account(accounts)
        elif choice == '4':
            deposit_money(accounts)
        elif choice == '5':
            withdraw_money(accounts)
        elif choice == '6':
            view_transactions(accounts)
        elif choice == '7':
            print("Thank you for using the ATM. Goodbye!")
            break
        else:
            print("Invalid choice. Please try again.")

if __name__ == "__main__":
    main()