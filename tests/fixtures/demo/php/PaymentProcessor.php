<?php
// Payment Processor - demonstrates various naming styles
class PaymentProcessor {
    private $api_key;
    private $merchant_id;
    private $transaction_fee;

    public function __construct($config) {
        $this->api_key = $config['api_key'];
        $this->merchant_id = $config['merchant_id'];
        $this->transaction_fee = $config['fee'];
    }

    // Good naming: clear, descriptive
    public function processPayment($amount, $currency, $customer_id) {
        $transaction = $this->createTransaction($amount, $currency);
        $result = $this->submitToGateway($transaction);
        return $this->handleResponse($result);
    }

    // Bad naming: abbreviations, unclear
    public function procTx($amt, $cur, $cid) {
        $tx = $this->mkTx($amt, $cur);
        $res = $this->sendApi($tx);
        return $this->parseRes($res);
    }

    private function createTransaction($amount, $currency) {
        return [
            'amount' => $amount,
            'currency' => $currency,
            'merchant' => $this->merchant_id,
            'fee' => $this->transaction_fee
        ];
    }

    private function submitToGateway($transaction) {
        $json = json_encode($transaction);
        $response = $this->httpPost('https://api.payments.com/charge', $json);
        return json_decode($response, true);
    }

    private function handleResponse($response) {
        if ($response['status'] === 'success') {
            return ['success' => true, 'reference' => $response['ref']];
        }
        return ['success' => false, 'error' => $response['error']];
    }

    // Private helper with mixed naming
    private function mkTx($a, $c) {
        return ['amount' => $a, 'currency' => $c];
    }

    private function sendApi($data) {
        $ch = curl_init('https://api.payments.com/charge');
        curl_setopt($ch, CURLOPT_POSTFIELDS, json_encode($data));
        $out = curl_exec($ch);
        curl_close($ch);
        return $out;
    }

    private function parseRes($json) {
        $obj = json_decode($json, true);
        return $obj;
    }
}
?>
