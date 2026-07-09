##
## EPITECH PROJECT, 2025
## theplazza
## File description:
## ParamWindows
##

import tkinter as tk
import ttkbootstrap as tb
from ttkbootstrap.toast import ToastNotification
from windows.PlazzaInterface import PlazzaInterface

class ParamWindow:
    def __init__(self, root):
        """
        Initializes the main window for configuring kitchen parameters.

        :param root: The root window of the application.
        """
        self.root = root
        self.root.title("🍕 Plazza Launcher 🍕")
        self.root.geometry("600x400")
        self.root.resizable(False, False)
        self.root.bind("<Escape>", lambda e: self.root.quit())

        tb.Label(root, text="Welcome to Plazza Pizza Command Center!", font=("Arial", 16), bootstyle="primary").pack(pady=20)
        tb.Label(root, text="Configure your kitchen settings below:", font=("Arial", 12)).pack(pady=10)
        
        tb.Label(root, text="Multiplier (e.g. 1.5):").pack(pady=5)
        self.multiplier_entry = tb.Entry(root, bootstyle="info")
        self.multiplier_entry.insert(0, "1")
        self.multiplier_entry.pack(pady=5)

        tb.Label(root, text="Cooks per Kitchen:").pack(pady=5)
        self.cooks_entry = tb.Entry(root, bootstyle="info")
        self.cooks_entry.insert(0, "5")
        self.cooks_entry.pack(pady=5)

        tb.Label(root, text="Refill Time (ms):").pack(pady=5)
        self.refill_entry = tb.Entry(root, bootstyle="info")
        self.refill_entry.insert(0, "5000")
        self.refill_entry.pack(pady=5)

        self.launch_btn = tb.Button(root, text="Launch Kitchen", command=self.launch_kitchen, bootstyle="success").pack(pady=10)
    
    def show_toast(self, message, title="Info", alert=False):
        style = "warning" if alert else "success"
        icon = "!" if alert else "✓"
        self.last_toast = ToastNotification(
            master=self.root,
            title=title,
            message=message,
            bootstyle=style,
            icon=icon,
            alert=alert,
            duration=1000,
            position=("top", "center")
        )
        self.last_toast.show_toast()

    def launch_kitchen(self):
        """
        Validates input fields and launches a PlazzaInterface with the provided parameters.
        """
        multiplier = self.multiplier_entry.get().strip()
        cooks = self.cooks_entry.get().strip()
        refill = self.refill_entry.get().strip()

        if not multiplier or not cooks or not refill:
            self.show_toast("Please fill in all fields.", "Input Error", alert=True)
            return
        multiplier = multiplier.replace(',', '.')
        try:
            float(multiplier)
            int(cooks)
            int(refill)
        except ValueError:
            self.show_toast("Invalid input. Please enter valid numbers.", "Input Error", alert=True)
            return
        second_window = tb.Toplevel(self.root)
        PlazzaInterface(second_window, multiplier, cooks, refill)
