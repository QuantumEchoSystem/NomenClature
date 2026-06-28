# Data Analyzer - demonstrates naming conventions in Python
import json
import csv
from collections import defaultdict

class DataAnalyzer:
    """Analyzes sales data and generates reports."""
    
    def __init__(self, data_source):
        self.data_source = data_source
        self.cache = {}
        self.results = {}
    
    # Good naming: descriptive, follows PEP8
    def load_sales_data(self, file_path):
        """Load sales data from CSV file."""
        with open(file_path, 'r') as f:
            reader = csv.DictReader(f)
            return list(reader)
    
    def calculate_total_revenue(self, sales_data):
        """Calculate total revenue from sales records."""
        total = 0
        for sale in sales_data:
            total += float(sale['amount'])
        return total
    
    def group_by_category(self, sales_data):
        """Group sales data by product category."""
        categories = defaultdict(list)
        for sale in sales_data:
            categories[sale['category']].append(sale)
        return dict(categories)
    
    def generate_monthly_report(self, sales_data, year, month):
        """Generate monthly sales report."""
        filtered = [
            s for s in sales_data 
            if s['date'].startswith(f'{year}-{month:02d}')
        ]
        return {
            'period': f'{year}-{month:02d}',
            'total_sales': len(filtered),
            'revenue': self.calculate_total_revenue(filtered),
            'categories': self.group_by_category(filtered)
        }
    
    # Bad naming: abbreviations, unclear
    def calc_tot(self, d):
        t = 0
        for s in d:
            t += float(s['amount'])
        return t
    
    def grp_by_cat(self, d):
        cats = defaultdict(list)
        for s in d:
            cats[s['category']].append(s)
        return dict(cats)
    
    def gen_rpt(self, d, y, m):
        f = [s for s in d if s['date'].startswith(f'{y}-{m:02d}')]
        return {
            'period': f'{y}-{m:02d}',
            'cnt': len(f),
            'rev': self.calc_tot(f),
            'cats': self.grp_by_cat(f)
        }
    
    # Mixed naming: some good, some bad
    def process_data(self, raw_data):
        """Process raw data into structured format."""
        processed = []
        for item in raw_data:
            processed.append({
                'id': item['id'],
                'value': float(item['amount']),
                'category': item['cat']  # abbreviated key
            })
        return processed

def main():
    analyzer = DataAnalyzer('sales.csv')
    data = analyzer.load_sales_data('2024_sales.csv')
    
    # Using good method names
    report = analyzer.generate_monthly_report(data, 2024, 6)
    print(f"June 2024 Revenue: ${report['revenue']:.2f}")
    
    # Using bad method names (same functionality)
    report2 = analyzer.gen_rpt(data, 2024, 7)
    print(f"July 2024 Revenue: ${report2['rev']:.2f}")

if __name__ == '__main__':
    main()
