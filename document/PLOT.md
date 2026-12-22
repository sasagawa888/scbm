# Plot library


# Preparation
The Plot library utilizes the C language embedding feature. Therefore, it needs to be compiled first. Please follow the steps below to compile it.

```
make prolog
```

# Specification

- open_plot/0

- send_plot(Msg)

- close_plot/0

## Example: Plot a sine curve

Make sure `gnuplot` is on your `PATH`. After running `make prolog`, start
`./scbm` from the repository root and enter these two queries:

```prolog
['./library/plot.o'].
open_plot,
    send_plot('set terminal svg'),
    send_plot('set output "sine.svg"'),
    send_plot('plot [-2*pi:2*pi] sin(x)'),
    close_plot.
```

After `close_plot` returns, open `sine.svg` in a browser to see two full
cycles of the sine curve. Running the example again overwrites the file.

![screen3.png](screen3.png)

