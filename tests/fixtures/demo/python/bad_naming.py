# Python file with naming convention violations

class userManagement:  # Should be UserManagement (PascalCase)
    def __init__(self):
        self.userName = "John"  # Should be user_name (snake_case)
        self.emailAddress = "john@example.com"  # Should be email_address
        self.isActive = True  # Should be is_active

    def get_user_by_id(self, user_id):  # OK - snake_case
        result = self.database.query("SELECT * FROM users WHERE id = ?", [user_id])
        return result

    def createNewUser(self, data):  # Should be create_new_user
        user = userManagement()
        user.userName = data['name']
        user.emailAddress = data['email']
        user.isActive = True
        return user

    def update_user_status(self, user_id, new_status):  # OK
        query = "UPDATE users SET status = ? WHERE id = ?"
        self.database.execute(query, [new_status, user_id])

    def deleteUserById(self, user_id):  # Should be delete_user_by_id
        self.database.execute("DELETE FROM users WHERE id = ?", [user_id])

    def processPayment(self, amount, currency):  # Should be process_payment
        transaction = self.createTransaction(amount, currency)
        result = self.submitToGateway(transaction)
        return self.handleResponse(result)

    def createTransaction(self, amount, currency):  # Should be create_transaction
        return {'amount': amount, 'currency': currency}

    def submitToGateway(self, transaction):  # Should be submit_to_gateway
        return {'status': 'success'}

    def handleResponse(self, response):  # Should be handle_response
        return response
