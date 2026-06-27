# Context mismatch: billing function uses non-financial variable names
class BillingService:
    def calculate_invoice(self):
        # These variable names don't match billing context
        widget = 10
        sprocket = widget * 3
        return sprocket
