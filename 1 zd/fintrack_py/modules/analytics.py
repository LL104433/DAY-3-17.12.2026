from typing import List, Dict
from models import Transaction

def expenses_by_category(transactions: List[Transaction]) -> Dict[str, float]:
    summary: Dict[str, float] = {}
    for tx in transactions:
        if tx.tx_type == "expense":
            summary[tx.category] = summary.get(tx.category, 0.0) + tx.amount
    return summary

def calculate_totals(transactions: List[Transaction]) -> Dict[str, float]:
    total_income = sum(tx.amount for tx in transactions if tx.tx_type == "income")
    total_expense = sum(tx.amount for tx in transactions if tx.tx_type == "expense")
    return {
        "income": total_income,
        "expense": total_expense,
        "balance": total_income - total_expense,
    }
