document.getElementById('accountForm').addEventListener('submit', function(event) {
    event.preventDefault();

    const name = document.getElementById('name').value;
    const accNumber = document.getElementById('acc_number').value;
    const accType = document.getElementById('acc_type').value;
    const balance = document.getElementById('balance').value;

    const accountData = {
        name,
        acc_number: accNumber,
        acc_type: accType,
        balance: parseFloat(balance),
        transactions: []
    };

    // Send account data to the backend (Python)
    fetch('/add_account', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify(accountData)
    })
    .then(response => response.json())
    .then(data => {
        alert(data.message);
        document.getElementById('accountForm').reset();
    })
    .catch(error => console.error('Error:', error));
});

document.getElementById('showAccounts').addEventListener('click', function() {
    fetch('/show_accounts')
        .then(response => response.json())
        .then(accounts => {
            const accountsList = document.getElementById('accountsList');
            accountsList.innerHTML = ''; // Clear previous list
            accounts.forEach(account => {
                accountsList.innerHTML += `<p>Name: ${account.name}, Acc No: ${account.acc_number}, Type: ${account.acc_type}, Balance: $${account.balance}</p>`;
            });
        })
        .catch(error => console.error('Error:', error));
});