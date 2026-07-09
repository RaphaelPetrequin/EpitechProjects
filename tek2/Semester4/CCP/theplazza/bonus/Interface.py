##
## EPITECH PROJECT, 2025
## theplazza
## File description:
## Interface
##

import ttkbootstrap as tb
from windows.ParamWindows import ParamWindow

if __name__ == "__main__":
    app = tb.Window(themename="superhero")
    ParamWindow(app)
    app.mainloop()
