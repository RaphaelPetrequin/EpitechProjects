##
## EPITECH PROJECT, 2025
## theplazza
## File description:
## PlazaInterface
##

import os
import subprocess
import tkinter as tk
import ttkbootstrap as tb
from ttkbootstrap.constants import *
from PIL import Image, ImageTk
from tkinter import messagebox
from constants.constant import PIZZAS, PRICES, SIZES

#region CommandClass
class Command:
    def __init__(self, name, filename, size, quantity):
        self.name = name
        self.filename = filename
        self.size = size
        self.quantity = quantity
        self.price = PRICES.get(name, 0.0) * quantity * (1 + 0.2 * SIZES.index(size))

    def __str__(self):
        return f"{self.name} {self.size} x{self.quantity}"
#endregion

#region PlazzaInterface
class PlazzaInterface:
    def __init__(self, root, multiplier, cooks, refill_time):
        self.root = root
        self.root.title("Pizza Command Center 🍕")
        self.root.geometry("700x500")
        self.root.resizable(False, False)
        self.notebook = tb.Notebook(self.root)
        self.notebook.pack(expand=True, fill='both')

        self.order_frame = tb.Frame(self.notebook)
        self.cart_frame = tb.Frame(self.notebook)
        self.log_frame = tb.Frame(self.notebook)

        self.notebook.add(self.order_frame, text="🛒 Order")
        self.notebook.add(self.cart_frame, text="🧾 Cart")
        self.notebook.add(self.log_frame, text="📜 Logs")

        self.process = subprocess.Popen(
            ["./plazza", multiplier, cooks, refill_time],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            universal_newlines=True,
            bufsize=1
        )
        self.pizza_images = {}
        self.small_pizza_images = {}
        self.build_order_tab()
        self.build_cart_tab()
        self.build_log_tab()

        self.start_log_reader()

    def build_order_tab(self):
        self.order_canvas = tk.Canvas(self.order_frame, borderwidth=0, highlightthickness=0)
        self.order_scrollbar = tb.Scrollbar(self.order_frame, orient="vertical", command=self.order_canvas.yview)
        self.order_canvas.configure(yscrollcommand=self.order_scrollbar.set)

        self.order_canvas.pack(side="left", fill="both", expand=True)
        self.order_scrollbar.pack(side="right", fill="y")
        self.order_scrollable_frame = tb.Frame(self.order_canvas)
        self.order_canvas.bind("<Configure>", lambda e: self.order_canvas.configure(scrollregion=self.order_canvas.bbox("all")))
        self.order_canvas.create_window((0, 0), window=self.order_scrollable_frame, anchor="nw")
        self.order_canvas.bind_all("<MouseWheel>", lambda e: self.order_canvas.yview_scroll(int(-1*(e.delta/120)), "units"))

        for index, (name, img_file) in enumerate(PIZZAS):
            frame = tb.Labelframe(self.order_scrollable_frame, text=name)
            frame.grid(row=index // 4, column=index % 4, padx=30, pady=15, sticky="nsew")

            img_path = os.path.join("bonus/assets", img_file)
            image = Image.open(img_path).resize((100, 100))
            photo = ImageTk.PhotoImage(image)
            self.pizza_images[name] = photo            

            img_label = tk.Label(frame, image=photo)
            img_label.pack(pady=5)

            size_var = tk.StringVar()
            size_menu = tb.OptionMenu(frame, size_var, *SIZES)
            size_var.set("M")
            size_menu.pack(pady=5)

            quantity_var = tk.IntVar(value=1)
            quantity_spin = tb.Spinbox(frame, from_=1, to=100, textvariable=quantity_var, width=5)
            quantity_spin.pack(pady=5)

            add_button = tb.Button(frame, text="Add to Cart", bootstyle="success",
                                   command=lambda n=name, s=size_var, q=quantity_var: self.add_to_cart(n, img_path, s.get(), q.get()))
            add_button.pack(pady=5)

    def build_cart_tab(self):
        self.cart = []
        self.cart_canvas = tk.Canvas(self.cart_frame, borderwidth=0, highlightthickness=0)
        self.cart_scrollbar = tb.Scrollbar(self.cart_frame, orient="vertical", command=self.cart_canvas.yview)
        self.cart_canvas.bind("<Configure>", lambda e: self.cart_canvas.configure(scrollregion=self.cart_canvas.bbox("all")))
        self.cart_canvas.bind("<MouseWheel>", lambda e: self.cart_canvas.yview_scroll(int(-1*(e.delta/120)), "units"))
        self.cart_canvas.configure(yscrollcommand=self.cart_scrollbar.set)

        self.cart_canvas.pack(side="left", fill="both", expand=True)
        self.cart_scrollbar.pack(side="right", fill="y")
        self.cart_scrollable_frame = tb.Frame(self.cart_canvas)
        self.cart_canvas.create_window((0, 0), window=self.cart_scrollable_frame, anchor="nw")

        self.total_price = 0.0
        self.total_price_var = tk.DoubleVar(value=0.0)
        self.products_prices = []
        self.update_cart_content()

    def update_cart_content(self):
        # Clear the current cart content
        self.products_prices.clear()
        self.total_price = 0.0
        self.total_price = sum(self.products_prices)
        self.total_price_var.set(f"Total Price: ${self.total_price:.2f}")
        for widget in self.cart_scrollable_frame.winfo_children():
            widget.destroy()

        # Rebuild the cart content
        for index, command in enumerate(self.cart):
            if (type(command) is not Command):
                continue
            self.products_prices.append(command.price)

            frame = tb.Labelframe(self.cart_scrollable_frame, text=command.name, bootstyle="light")
            frame.grid(row=index, column=0, padx=10, pady=(10, 10), sticky="ew", columnspan=1)

            image = Image.open(command.filename).resize((50, 50))
            photo = ImageTk.PhotoImage(image)
            self.small_pizza_images[f"{command.name}_{index}"] = photo

            img_label = tk.Label(frame, image=photo)
            img_label.grid(row=0, column=0, padx=5, pady=5)

            size_value = command.size
            if size_value not in SIZES:
                size_value = "M"
            size_var = tk.StringVar(value=size_value)
            size_menu = tb.OptionMenu(frame, size_var, *SIZES)
            size_var.set(size_value)
            size_menu.grid(row=0, column=1, padx=(25, 10), pady=5)

            quantity_var = tk.IntVar(value=command.quantity)
            quantity_spin = tb.Spinbox(frame, from_=1, to=100, textvariable=quantity_var, width=5)
            quantity_var.set(command.quantity)
            quantity_spin.grid(row=0, column=2, padx=10, pady=5)

            price_var = tb.StringVar(value=command.price)
            price_label = tb.Label(frame, textvariable=price_var, bootstyle="info")
            price_label.grid(row=0, column=4, padx=10, pady=5)

            self.update_price(quantity_var, size_var, command, price_var)

            quantity_var.trace_add("write", lambda *args, c=command, q=quantity_var, s=size_var, p=price_var: self.update_price(q, s, c, p))
            size_var.trace_add("write", lambda *args, c=command, q=quantity_var, s=size_var, p=price_var: self.update_price(q, s, c, p))

            remove_button = tb.Button(frame, text="Remove", bootstyle="danger",
                                     command=lambda c=command: self.cart.remove(c) or self.update_cart_content())
            remove_button.grid(row=0, column=3, padx=10, pady=5)

        self.total_price_label = tb.Label(self.cart_scrollable_frame, textvariable=self.total_price_var, bootstyle="primary")
        self.total_price_label.grid(row=len(self.cart), column=0, padx=10, pady=10, sticky="w", columnspan=4)
        state_string = "normal" if len(self.cart) > 0 else "disabled"
        self.send_button = tb.Button(self.cart_scrollable_frame, text="Send Order", bootstyle="primary", state=state_string, command=self.send_command)
        self.send_button.grid(row=len(self.cart) + 1, column=0, padx=10, pady=10, sticky="w", columnspan=4)

    def update_price(self, quantity_var, size_var, command, price_var):
        try:
            quantity = quantity_var.get()
            size = size_var.get()
            size_index = SIZES.index(size)
            base_price = PRICES[command.name]
            command_price = base_price * quantity * (1 + 0.2 * size_index)
            self.products_prices[self.cart.index(command)] = command_price
            self.total_price = sum(self.products_prices)
            self.total_price_var.set(f"Total Price: ${self.total_price:.2f}")
            price_var.set(f"Price: ${command_price:.2f}")
        except Exception as e:
            print(f"Error updating price: {e}")

    def build_log_tab(self):
        self.log_output = tk.Text(self.log_frame, height=25, width=80)
        self.log_output.pack(padx=10, pady=10)
        self.log_output.insert(tk.END, "Waiting for logs...")

    def add_to_cart(self, name, image_path, size, quantity):
        item = Command(name, image_path, size, quantity)

        for existing_item in self.cart:
            if existing_item.name == item.name and existing_item.size == item.size:
                existing_item.quantity += item.quantity
                self.update_cart_content()
                return
        self.cart.append(item)
        self.update_cart_content()

    def send_command(self):
        str_command = "; ".join([str(item) for item in self.cart if isinstance(item, Command)])
        try:
            self.process.stdin.write(str_command + "\n")
            self.process.stdin.flush()
        except Exception as e:
            messagebox.showerror("Error", f"Failed to send command: {e}")
        self.cart.clear()
        self.update_cart_content()

    def start_log_reader(self):
        try:
            self.log_file = open("log", "r")
            self.log_file.seek(0, 2)
        except Exception as e:
            print(f"Error opening log file: {e}")
            self.log_file = None
        self.read_output()

    def read_output(self):
        if self.log_file:
            line = self.log_file.readline()
            while line:
                self.log_output.config(state='normal')
                self.log_output.insert(tk.END, line)
                self.log_output.yview(tk.END)
                self.log_output.config(state='disabled')
                line = self.log_file.readline()
        self.root.after(100, self.read_output)

    def __del__(self):
        try:
            self.process.terminate()
        except Exception:
            pass
        if hasattr(self, 'log_file') and self.log_file:
            self.log_file.close()
        for img in self.pizza_images.values():
            img.close()
        for img in self.small_pizza_images.values():
            img.close()
#endregion