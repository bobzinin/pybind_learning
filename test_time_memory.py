from fastdict import FastDict

import random
import string
import timeit
import matplotlib.pyplot as plt
import sys

import numpy as np

import tracemalloc

random.seed(32)


def generate_data(size=10000):
    keys = [''.join(random.choices(string.ascii_letters, k=10)) for temp in range(size)]
    values = [''.join(random.choices(string.ascii_letters, k=10)) for temp in range(size)]
    return dict(zip(keys, values))


def test_std_dict_write(data):
    def run():
        tracemalloc.start()
        d = {}
        for k, v in data.items():
            d[k] = v

        current, peak = tracemalloc.get_traced_memory()
        return (d, current / 1024)

    t = timeit.timeit(run, number=10)

    s = run()[1]

    return (t, s)


def test_FastDict_write(data):
    def run():
        tracemalloc.start()
        d = FastDict()
        for k, v in data.items():
            d[k] = v

        current, peak = tracemalloc.get_traced_memory()
        return (d, current / 1024)

    t = timeit.timeit(run, number=10)
    s = run()[1]

    return (t, s)


def test_std_dict_read(data, test_keys):
    d = dict(data)

    def run():
        for k in test_keys:
            temp = d[k]

    t = timeit.timeit(run, number=10)


def test_FastDict_read(data, test_keys):
    d = FastDict()
    for k, v in data.items(): d[k] = v

    def run():
        for k in test_keys:
            temp = d[k]

    t = timeit.timeit(run, number=10)

    return t


write_n = np.arange(0, 20000, 1000)

write_t_std = []
write_m_std = []
write_m_my = []
write_t_my = []

for elem in write_n:
    data = generate_data(elem)
    (t, m) = test_std_dict_write(data)
    write_m_std.append(m)
    write_t_std.append(t)

    (t, m) = test_FastDict_write(data)
    write_m_my.append(m)
    write_t_my.append(t)


fig, ax = plt.subplots()
ax.plot(write_n, write_m_std, label="standard dict")
ax.plot(write_n, write_m_my, label="my dict")
ax.set_xlabel("n")
ax.set_ylabel("memory, kb")
ax.set_title("Memory consumption")

ax.grid()
ax.legend()
fig.savefig("images/plot_mem.png")

fig, ax = plt.subplots()
ax.plot(write_n, write_t_std, label="standard dict")
ax.plot(write_n, write_t_my, label="my dict")
ax.set_xlabel("n")
ax.set_ylabel("time, ms")
ax.set_title("Time consumption")

ax.grid()
ax.legend()
fig.savefig("images/plot_time.png")