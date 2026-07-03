import tkinter as tk
from tkinter import messagebox
from datetime import datetime

DATA_FILE = "data.txt"


# ========== 数据层 ==========
def now():
    return datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def add_record(type_, amount, note):
    with open(DATA_FILE, "a", encoding="utf-8") as f:
        f.write(f"{now()},{type_},{amount},{note}\n")


def get_records():
    try:
        with open(DATA_FILE, "r", encoding="utf-8") as f:
            return f.readlines()
    except FileNotFoundError:
        return []


# ========== 逻辑 ==========
def add_income():
    try:
        amount = float(entry_amount.get())
        note = entry_note.get()
        add_record("收入", amount, note)
        messagebox.showinfo("成功", "收入已记录")
        clear_inputs()
    except:
        messagebox.showerror("错误", "请输入正确金额")


def add_expense():
    try:
        amount = float(entry_amount.get())
        note = entry_note.get()
        add_record("支出", amount, note)
        messagebox.showinfo("成功", "支出已记录")
        clear_inputs()
    except:
        messagebox.showerror("错误", "请输入正确金额")


def show_records():
    records = get_records()

    text_output.delete("1.0", tk.END)

    if not records:
        text_output.insert(tk.END, "暂无记录\n")
        return

    text_output.insert(tk.END, "时间 | 类型 | 金额 | 备注\n")
    text_output.insert(tk.END, "-" * 50 + "\n")

    for line in records:
        text_output.insert(tk.END, line)


def show_balance():
    income = 0
    expense = 0

    for line in get_records():
        _, t, amount, _ = line.strip().split(",")
        amount = float(amount)

        if t == "收入":
            income += amount
        else:
            expense += amount

    messagebox.showinfo(
        "统计",
        f"总收入：{income}\n总支出：{expense}\n余额：{income - expense}"
    )


def clear_inputs():
    entry_amount.delete(0, tk.END)
    entry_note.delete(0, tk.END)


# ========== UI ==========
root = tk.Tk()
root.title("记账本 GUI版")
root.geometry("500x500")


tk.Label(root, text="金额").pack()
entry_amount = tk.Entry(root)
entry_amount.pack()


tk.Label(root, text="备注").pack()
entry_note = tk.Entry(root)
entry_note.pack()


tk.Button(root, text="记录收入", command=add_income).pack(pady=5)
tk.Button(root, text="记录支出", command=add_expense).pack(pady=5)
tk.Button(root, text="查看记录", command=show_records).pack(pady=5)
tk.Button(root, text="查看统计", command=show_balance).pack(pady=5)


text_output = tk.Text(root, height=15)
text_output.pack(pady=10)


root.mainloop()