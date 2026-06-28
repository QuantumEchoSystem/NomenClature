// JavaScript file with naming convention violations

class user_management {  // Should be UserManagement (PascalCase)
    constructor() {
        this.user_name = "John";  // Should be userName (camelCase)
        this.email_address = "john@example.com";  // Should be emailAddress
        this.is_active = true;  // Should be isActive
    }

    get_user_by_id(user_id) {  // Should be getUserById
        const result = this.database.query("SELECT * FROM users WHERE id = ?", [user_id]);
        return result;
    }

    create_new_user(data) {  // Should be createNewUser
        const user = new user_management();
        user.user_name = data['name'];
        user.email_address = data['email'];
        user.is_active = true;
        return user;
    }

    update_user_status(user_id, new_status) {  // Should be updateUserStatus
        const query = "UPDATE users SET status = ? WHERE id = ?";
        this.database.execute(query, [new_status, user_id]);
    }

    delete_user_by_id(user_id) {  // Should be deleteUserById
        this.database.execute("DELETE FROM users WHERE id = ?", [user_id]);
    }

    process_payment(amount, currency) {  // Should be processPayment
        const transaction = this.create_transaction(amount, currency);
        const result = this.submit_to_gateway(transaction);
        return this.handle_response(result);
    }

    create_transaction(amount, currency) {  // Should be createTransaction
        return { amount, currency };
    }

    submit_to_gateway(transaction) {  // Should be submitToGateway
        return { status: 'success' };
    }

    handle_response(response) {  // Should be handleResponse
        return response;
    }
}

module.exports = user_management;
