from storage import MemoryStorage
from modules.validator import validate_transaction
from modules.analytics import calculate_totals, expenses_by_category
from modules.exporter import export_to_csv, export_to_json

def run():
    db = MemoryStorage()
    while True:
        print("\n=== FinTrack ===")
        print("1. Добавить операцию | 2. Список | 3. Аналитика | 4. Экспорт | 0. Выход")
        cmd = input("Выбор: ").strip()

        if cmd == "1":
            title = input("Название: ")
            try:
                amount = float(input("Сумма: "))
            except ValueError:
                print("Ошибка: сумма должна быть числом.")
                continue
            category = input("Категория: ")
            tx_type = input("Тип (income/expense): ")

            ok, message = validate_transaction(title, amount, category, tx_type)
            if not ok:
                print(message)
                continue

            db.add(title, amount, category, tx_type)
            print("Сохранено.")

        elif cmd == "2":
            for t in db.get_all():
                print(f"[{t.id}] {t.tx_type.upper()}: {t.title} — {t.amount:.2f} ({t.category})")

        elif cmd == "3":
            transactions = db.get_all()
            totals = calculate_totals(transactions)
            print(f"Доход: {totals['income']:.2f}")
            print(f"Расход: {totals['expense']:.2f}")
            print(f"Баланс: {totals['balance']:.2f}")
            print("Расходы по категориям:")
            for cat, total in expenses_by_category(transactions).items():
                print(f"  {cat}: {total:.2f}")

        elif cmd == "4":
            fmt = input("Формат (csv/json): ").strip().lower()
            transactions = db.get_all()
            if fmt == "csv":
                export_to_csv(transactions, "report.csv")
                print("Сохранено в report.csv")
            elif fmt == "json":
                export_to_json(transactions, "report.json")
                print("Сохранено в report.json")
            else:
                print("Неизвестный формат.")

        elif cmd == "0":
            break

if __name__ == "__main__":
    run()