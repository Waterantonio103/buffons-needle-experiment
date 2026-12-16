#Tutorials on https://matplotlib.org/ used as help/inspiration
#AI used as helper for piping

import sys
from array import array
from struct import Struct

import matplotlib.pyplot as plt
from matplotlib.collections import LineCollection

header_format = Struct("@3q2d")
needle_format = Struct("@4d")


def read_exact(stream, size, description):
    data = stream.read(size)
    if len(data) != size:
        raise SystemExit(f"Incomplete {description}")
    return data


def main():
    stream = sys.stdin.buffer
    header = read_exact(stream, header_format.size, "plot header")
    line_count, total_needles, plotted_needles, width, height = header_format.unpack(header)

    lines = array("d")
    lines.frombytes(read_exact(stream, line_count * lines.itemsize, "floorboard positions"))
    floorboards = [y for y in lines if 0 < y <= height]

    records = read_exact(stream, plotted_needles * needle_format.size, "needle coordinates")
    segments = [((ax, ay), (bx, by)) for ax, ay, bx, by in needle_format.iter_unpack(records)]

    _, axes = plt.subplots(layout="constrained")
    axes.update_datalim([(0, 0), (width, height)])
    if floorboards:
        axes.hlines(floorboards, 0, width, colors="#59636e", linewidth=1.2)
    if segments:
        linewidth = min(1.0, (1_000 / plotted_needles) ** 0.5)
        axes.add_collection(LineCollection(segments, colors="#0072b2", linewidths=linewidth, alpha=0.45))

    axes.autoscale_view()
    axes.set_aspect("equal", adjustable="box")
    axes.set(xlabel="x", ylabel="y", title=f"Needles shown: {plotted_needles:,} of {total_needles:,}")
    plt.show()


if __name__ == "__main__":
    main()
