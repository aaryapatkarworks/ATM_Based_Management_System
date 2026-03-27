from flask import Flask, request, jsonify
import json

app = Flask(__name__)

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

@app.route('/add_account', methods=['POST'])
def add_account():
    account_data = request.json
    accounts = load_accounts()
    
    accounts.append(account_data)
    
    save_accounts(accounts)
    
    return jsonify(message='Account added successfully!')

@app.route('/show_accounts', methods=['GET'])
def show_accounts():
    accounts = load_accounts()
    
    return jsonify(accounts)

if __name__ == '__main__':
    app.run(debug=True)