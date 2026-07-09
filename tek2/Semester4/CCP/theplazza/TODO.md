# TODO

## Usage ##

`./plazza 2 5 2000`

1st param   -> multiplier for the cooking time of the pizzas, must handle numbers between 0 to 1 and vers l'infini et l'au-dela.  
2nd param   -> number of cooks per kitchen.  
3rd param   -> time in milliseconds used by the kitchen stock to replace ingredients. [more details in the end of kitchens](#kitchens)

---

## Reception ##

- The reception must be an **interactive shell** [more details](#interactive-shell) with at least these actions possible:  
    *✓ Commands of a pizza though command line, for example `regina XXL x7`. [more details](#a-strict-pizza-ordering)*  
    ✓ Displays the kitchens status using `status` command, including the current occupancy of the cooks, as well as theirs stocks of ingredients.

*- The reception must open a new kitchen if the existing kitchen can’t accept anymore order.*

---

## Kitchens ##

*- They are **child processes** created progressively when needed.*

*- They have predetermined nb of cooks based on the 2nd params. [see usage](#usage) / [see cooks](#cooks)*

- You must propose an object encapsulation for each of the following notions:
    ✓ Processes  
    ✓ Threads  
    ✓ Mutex  
    ✓ Conditional variables

/!\ These 4 abstractions represents a very important part of the points available in the scale.  
If you want pountos, you should execute this encapsulation intelligently... /!\

*- Each kitchen can not accept more than 2 X [nb of cooks] pizza (pizza to cook or pizza waiting to be cooked).*  
  *A kitchen must refuse any command of pizza over this number.*

*- Kitchens communicate with the reception thanks to an IPC (free to choose):*  
    *✓ You must propose an object encapsulation for the choosen IPC you’re using. This encapsulation CAN offer overload for the operators << and >>.*

*- If a kitchen doesn’t work for more than 5 seconds, it must close.*

*- A kitchen possess a stock of ingredients that contains, when created, 5 units of each ingredient:*  
    *✓ The stock regenerate 1 units of each ingredients every N milliseconds. N being the number passed in the command line at the start of the program.*
(n is the 3rd arg [see more](#usage))

---

## Pizzas ##

When the information is flowing through the choosen IPC, information about the command  
and pizzas return MUST be serialized. You MUST use the following definition of value:

```cpp
enum PizzaType
{
    Regina = 1 ,
    Margarita = 2 ,
    Americana = 4 ,
    Fantasia = 8
};

enum PizzaSize
{
    S = 1 ,
    M = 2 ,
    L = 4 ,
    XL = 8 ,
    XXL = 16
};
```

Within communication, pizza are passing through, using the form of an opaque object type of your choice.  
It must be possible to use operators pack and unpack on this type to serialize or to unserialize data.

You must manage the following pizzas:  
✓ Margarita: Contains dough, tomato and gruyere. Baked in 1 sec * multiplier.  
✓ Regina: Contains dough, tomato, gruyere, ham, mushrooms. Baked in 2 secs * multiplier.  
✓ Americana: Contains dough, tomato, gruyere, steak. Baked in 2 secs * multiplier.  
✓ Fantasia: Contains dough, tomato, eggplant, goat cheese and chief love. Baked in 4 secs * multiplier.  
(Being able to add new pizzas very simply (abstraction?) is a very easy bonus to get)

The multiplier is the 1st param. [see usage](#usage)

---

### interactive shell ###

The interactive shell must:

*- Be able to place more orders when the program is running.*

*- Allocate pizza by pizza to kitchens when receiving an order:*  
    *✓ When all the kitchens are saturated, it MUST create a new one.*

- Always allocate pizza to kitchens so that the occupancy is as balanced as possible:  
    ✓ You must not have one kitchen with all the pizzas and the others not doing anything!

*- When an order is ready, the reception MUST display the information to the user and keep a record:*  
    *✓ A log file on top of other displays should be a good idea.*


### A strict pizza ordering ###

An order (`S` for the exemple) must be like:

✓ S := TYPE SIZE NUMBER [; TYPE SIZE NUMBER ]*  
✓ TYPE := [ a .. zA .. Z ]+  
✓ SIZE := S | M | L | XL | XXL  
✓ NUMBER := x [1..9][0..9]*

✓ Exemple:
```bash
    regina XXL x2; fantasia M x3; margarita S x1
```

### Cooks ###

- Cooks are **threads**. If no task added they yield.

- These threads must be scheduled by a Thread Pool local to each kitchen.

- A cook will not prepare more than one pizza at a time.
