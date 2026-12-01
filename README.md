# C-Programs

A collection of small C programs for practicing programming fundamentals, along with a terminal Snake game.

## Programs

| File | What it explores |
| --- | --- |
| `Calculator.c` | Basic arithmetic using a `switch` statement |
| `DayOfWeek.c` | Selecting a day using `switch` |
| `AgeCheck.c` and `if_statements.c` | Boolean checks and conditional statements |
| `LogicalOperators.c` | Logical operators in a temperature check |
| `Functions.c`, `FunctionProtype.c`, `ReturnFunction.c` and `VeriableScope.c` | Functions, return values, prototypes and scope |
| `MovieTicket.c` | Ticket-price discounts using conditions |
| `RandomNumber.c` | Generating a random number |
| `WeightConvertioncalculator.c` | Converting between kilograms and pounds |
| `shoppingcartDiscount.c` | A terminal shopping-cart program |
| [`SnakeGame/`](./SnakeGame/) | A playable terminal Snake game |

These are learning exercises: source filenames are listed exactly as they appear in the repository.

## Compile and run a program

You need a C compiler such as Clang or GCC. On macOS, you can install Apple's Command Line Tools with `xcode-select --install` if a compiler is not already available.

From the repository directory, compile one source file and run it:

```sh
cc -std=c11 -Wall -Wextra Calculator.c -o calculator
./calculator
```

Replace `Calculator.c` and the output name to run another standalone program. Most files have their own `main` function, so compile them separately rather than combining all source files into one executable.

The programs print output with `printf`; interactive examples also use input functions such as `scanf` or `fgets`.

## Play Snake

```sh
cd SnakeGame
make
./snake
```

Use the arrow keys or `W`, `A`, `S`, `D` to move, `p` to pause and `q` to quit. See the [Snake README](./SnakeGame/README.md) for all controls and game rules.
