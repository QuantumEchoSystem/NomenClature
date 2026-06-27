# Good naming: all identifiers follow PEP8 and are meaningful
class InvoiceProcessor:
    def calculate_total_price(self, unit_price, quantity):
        tax_rate = 0.2
        subtotal = unit_price * quantity
        total_amount = subtotal * (1 + tax_rate)
        return total_amount

    def generate_invoice_id(self, customer_name):
        prefix = "INV"
        return f"{prefix}_{customer_name}"
