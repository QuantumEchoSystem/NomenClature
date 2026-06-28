<?php
// File with naming convention violations

class user_management {
    private $user_name;
    private $email_address;
    private $is_active;

    public function get_user_by_id($user_id) {
        $result = $this->database->query("SELECT * FROM users WHERE id = ?", [$user_id]);
        return $result;
    }

    public function create_new_user($data) {
        $user = new user_management();
        $user->user_name = $data['name'];
        $user->email_address = $data['email'];
        $user->is_active = true;
        return $user;
    }

    public function update_user_status($user_id, $new_status) {
        $query = "UPDATE users SET status = ? WHERE id = ?";
        $this->database->execute($query, [$new_status, $user_id]);
    }

    public function delete_user_by_id($user_id) {
        $this->database->execute("DELETE FROM users WHERE id = ?", [$user_id]);
    }
}
?>
