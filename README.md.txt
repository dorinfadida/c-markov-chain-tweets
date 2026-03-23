# C Markov Chain Tweets Generator

## Overview

This project generates random tweets using a Markov chain model built from a text corpus.
It learns the probability of word sequences and uses them to create new, random sentences.

## Features

* Builds a Markov chain from input text
* Tracks word transition frequencies
* Generates random tweet-like sentences
* Stops generation at terminal words or maximum length

## Project Structure

* `markov_chain.c` – core Markov chain logic
* `markov_chain.h` – data structures and function declarations
* `tweets_generator.c` – main program and tweet generation logic
* `linked_list.*` – linked list implementation used by the system

## Technologies

* C (C99 standard)
* Dynamic memory management
* Pointers and structs

## Build

Compile the project using:

```bash
gcc -Wall -Wextra -Wvla -std=c99 *.c -o tweets_generator
```

## Run

Example usage:

```bash
./tweets_generator 123 5 justdoit_tweets.txt
```

With optional word limit:

```bash
./tweets_generator 123 5 justdoit_tweets.txt 100
```

## Parameters

* First argument – random seed
* Second argument – number of tweets to generate
* Third argument – path to input text file
* Fourth argument (optional) – number of words to read from the file

## Notes

This project was developed as part of a university programming assignment
and demonstrates understanding of data structures and probabilistic models in C.
