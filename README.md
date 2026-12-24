[README.md](https://github.com/user-attachments/files/36804912/README.md)
# OOP_Project
# 🍔 Burger House

### A console-based restaurant management system written in C++ as an Object-Oriented Programming course project.

<br>

---

<br>

## 📌 What does it do?

### It takes orders, prints invoices, tracks ingredient stock and produces a daily report.

<br>

---

<br>

## ✨ Features

<br>

### 📋 Menu
### Shows each item with its price and ingredients.

<br>

### 🧾 Orders
### Create an order with several items and get a numbered invoice.

<br>

### ✏️ Order Management
### List, view, edit and cancel saved orders.

<br>

### 📦 Stock Tracking
### Ingredients are deducted when an item is ordered and returned when it is cancelled.

<br>

### 💰 Billing
### Optional 10% discount on orders of $50 or more, then 5% tax.

<br>

### 📊 Daily Report
### Invoices, sales, discounts, cost, profit and best seller.

<br>

---

<br>

## 🧩 OOP Concepts

<br>

### 🔒 Encapsulation: private data accessed through public functions.

### 🧬 Inheritance: `Ingredient` and `MenuItem` inherit from `Item`.

### 🏠 Composition: `Restaurant` owns its ingredients, menu items and invoices.

### 🔗 Aggregation: `MenuItem` points to ingredients it does not own.

### 🛠️ Constructors and destructor: initialize objects and release memory.

<br>

---

<br>

## ▶️ How to Run

<br>

### Using g++

```bash
g++ main.cpp -o burgerhouse
./burgerhouse
```

<br>

### Using Code::Blocks

### Open `main.cpp`, then press **F9**.

<br>

---

<br>

## ⚠️ Known Limitations

<br>

### • Data is not saved after the program closes.

### • Entering a letter instead of a number can end the program.
