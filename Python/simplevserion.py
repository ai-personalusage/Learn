# 记账本

DATA_FILE = "data.txt"


def add_record(type_, amount, note):
    with open(DATA_FILE, "a", encoding="utf-8") as f:
        f.write(f"{type_},{amount},{note}\n")


def show_records():
    try:
        with open(DATA_FILE, "r", encoding="utf-8") as f:
            lines = f.readlines()
            if not lines:
                print("暂无记录")
                return

            print("\n=== 所有记录 ===")
            for line in lines:
                t, amount, note = line.strip().split(",")
                print(f"{t} | {amount} | {note}")

    except FileNotFoundError:
        print("还没有任何记录")


def show_balance():
    income = 0
    expense = 0

    try:
        with open(DATA_FILE, "r", encoding="utf-8") as f:
            for line in f:
                t, amount, _ = line.strip().split(",")
                amount = float(amount)

                if t == "收入":
                    income += amount
                else:
                    expense += amount

        print(f"\n总收入：{income}")
        print(f"总支出：{expense}")
        print(f"余额：{income - expense}")

    except FileNotFoundError:
        print("还没有记录")


def main():
    while True:
        print("\n=== 记账本 ===")
        print("1. 记录收入")
        print("2. 记录支出")
        print("3. 查看记录")
        print("4. 查看余额")
        print("5. 退出")

        choice = input("请选择：")

        if choice == "1":
            amount = float(input("收入金额："))
            note = input("备注：")
            add_record("收入", amount, note)

        elif choice == "2":
            amount = float(input("支出金额："))
            note = input("备注：")
            add_record("支出", amount, note)

        elif choice == "3":
            show_records()

        elif choice == "4":
            show_balance()

        elif choice == "5":
            print("已退出")
            break

        else:
            print("无效选择")


if __name__ == "__main__":
    main()