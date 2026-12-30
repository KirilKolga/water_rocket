from static_parameters import *
from simulation import *

import matplotlib.pyplot as plt


_PLOT_STYLE = {
    "font.family": "serif",
    "font.size": 9,
    "axes.titlesize": 10,
    "axes.titleweight": "bold",
    "axes.spines.top": False,
    "axes.spines.right": False,
    "pdf.fonttype": 42,
}


def _show_plot(x, y, xlabel, ylabel, title, save_path):
    with plt.rc_context(_PLOT_STYLE):
        fig, ax = plt.subplots(figsize=(6.5, 2.5))
        ax.plot(x, y, color="black", linewidth=1.2)
        ax.set(xlabel=xlabel, ylabel=ylabel, title=title)
        ax.set_axisbelow(True)
        ax.grid(axis="y", color="0.85", linewidth=0.5)
        fig.tight_layout()
        if save_path is not None:
            fig.savefig(save_path, bbox_inches="tight")
        plt.show()


class Graph:
    def __init__(self, quantity_x: str, quantity_y: str, result: SimulationResult):
        self.result = result
        self.quantity_x_string = quantity_x
        self.quantity_y_string = quantity_y
        self.quantity_x = getattr(result, quantity_x)
        self.quantity_y = getattr(result, quantity_y)

    def show(self, save_path=None):
        _show_plot(
            self.quantity_x, self.quantity_y,
            valid_cols.get(self.quantity_x_string, self.quantity_x_string),
            valid_cols.get(self.quantity_y_string, self.quantity_y_string),
            f"{self.quantity_y_string} vs. {self.quantity_x_string}",
            save_path,
        )


class TimeGraph:
    def __init__(self, quantity: str, result: SimulationResult):
        self.result = result
        self.quantity_string = quantity
        self.quantity = getattr(result, quantity)

    def show(self, save_path=None):
        _show_plot(
            self.result.time, self.quantity,
            "Time (s)", valid_cols.get(self.quantity_string, self.quantity_string),
            f"{self.quantity_string} vs. time\n(max value: {self.quantity.max():.1f})",
            save_path,
        )
