# Lindenmayer Visualizer
This is a simple implementation of space-filling curves using Raylib.
Look at [sample curves](#sample-curves).

## How it works

[Space-filling](https://en.wikipedia.org/wiki/Space-filling_curve)
curves can be written using a set of grammar rules called the
[Lindenmayer system](https://en.wikipedia.org/wiki/L-system). This
writing system lends itself to the construction of expansion tree which
can in turn be used to generate the curves. Here are the steps of curve
generation.

1.  parsing arguments: main function expecets three arguments:

    - the degree of the curve
    - the animtion speed
    - the file to read the grammar rules of the curve from

2.  Parsing file input: The axiom, the grammar rules and other metadata
    about the curve are provided through an input file with the
    following syntax:

    ``` example
    A: <axiom>
    N: <number of rules>
       <rule 1>
       <rule 2>
       .
       .
       .
       <rule n>
    C: <comma separated list of constants>
    T: <angle of turns in degrees> 
    ```

Note that `C`{.verbatim} could contain variables if they are used to
draw the curve. See

1.  Construction of expansion tree: Using in-order traversal to
    recusrively construct the expansion tree upto the provided degree.
2.  Creating map: The tree is used to generate the \"points\" of the
    curve that are connected by stright lines when plotting the curve on
    window.
3.  Plotting the curve.

## How to install and run

You need a C compiler. You also need [Raylib](https://www.raylib.com/)
on machine.

1.  Clone the repository

    ``` bash
    git clone git@github.com:Amanuel94/lindenmayer-visualizer.git
    ```

2.  Write `input`{.verbatim}. Take a look at the sample below for
    defining the Lindenmayer grammar for a space-filling curve.

    ``` example
    A: 1
    N: 2
       AcBcAacaBcAcBbcbAcBcA
       BcAcBbcbAcBcAacaBcAcB
    C: a,b,c
    T: 90
    ```

3.  Run

    ``` bash
    make run
    ```

## Sample Spacefilling Curves []{#sample-curves}

1.  Hilbert\'s curve I

    ``` example
    A: 1
    N: 2
    aBcbAcAbcBa
    bAcaBcBacAb
    C: a,b,c
    T: 90
    ```

    ![](docs/capture/hilbert.gif)

2.  Koch Curve

    ``` example
    A: 1
    N: 1
    AaAbAbAaA
    C: a,b,A
    T: 90
    ```

    ![](docs/capture/koch.gif)

3.  Dragon curve

    ``` example
    A: 1
    N: 2
       AaB
       AbB
    C: a,b,A,B
    T: 90
    ```

    ![](docs/capture/dragon.gif)

4.  Sierpiniski\'s triangle

    ``` example
    A: 3
    N: 3
       AbBaAaBbA
       BB
       AbBbB
    C: a,b,A,B
    T: 120
    ```

![](docs/capture/sierpiniski.gif)


## How to contribute?

The project is in a very early stage where some even basic
functionalities are not supported. You are welcome to contribute. Here
are some places to start.

1.  Currently only three types of rules are supported: turn left, right,
    move forward. Add a more general system of input intake that allows
    the user to register rules\'s definition with some well-defined
    syntax.
2.  Parallelize tree construction and map creation.
3.  `__center_map`{.verbatim} does not work properly for non rectangular
    curves. Use boxing or other methods to correctly centeralize the map
    on the grid.
