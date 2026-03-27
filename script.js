let accounts = [];

function showTab(tabName) {
    const tabs = document.querySelectorAll('.tab');
    tabs.forEach(tab => {
        tab.style.display = 'none';
    });
    document.getElementById(tabName).style.display = 'block';
}

function addAccount() {
    const name = document.getElementById('name').value;
    const accountNumber = document.getElementById('accountNumber').value;
    const accountType = document.getElementById('accountType').value;
    const balance = parseFloat(document.getElementById('balance').value);

    const account = { name, accountNumber, accountType, balance };
    accounts.push(account);
    
    document.getElementById('name').value = '';
    document.getElementById('accountNumber').value = '';
    document.getElementById('accountType').value = '';
    document.getElementById('balance').value = '';
    
    alert("Account added successfully!");
}

function showAllAccounts() {
    const accountList = document.getElementById('accountList');
    accountList.innerHTML = '';

    accounts.forEach(account => {
        const li = document.createElement('li');
        li.textContent = `Name: ${account.name}, Account Number: ${account.accountNumber}, Type: ${account.accountType}, Balance: $${account.balance}`;
        accountList.appendChild(li);
    });
}

function deposit() {
    const accountNumber = document.getElementById('transAccountNumber').value;
    const amount = parseFloat(document.getElementById('amount').value);
    
    const account = accounts.find(acc => acc.accountNumber === accountNumber);
    
    if (account) {
        account.balance += amount;
        alert(`Deposited $${amount}. New balance: $${account.balance}`);
        document.getElementById('amount').value = '';
        showAllAccounts();
    } else {
        alert("Account not found!");
    }
}

function withdraw() {
    const accountNumber = document.getElementById('transAccountNumber').value;
    const amount = parseFloat(document.getElementById('amount').value);
    
    const account = accounts.find(acc => acc.accountNumber === accountNumber);
    
    if (account) {
        if (amount > account.balance) {
            alert("Insufficient funds!");
        } else {
            account.balance -= amount;
            alert(`Withdrew $${amount}. New balance: $${account.balance}`);
            document.getElementById('amount').value = '';
            showAllAccounts();
        }
    } else {
        alert("Account not found!");
    }
}