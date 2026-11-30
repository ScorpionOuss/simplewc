# Simple WC

A simple implementation of the Unix `wc` command written in C.

It counts the number of lines, words, and bytes in a file.

## Build

```bash
make
```

The executable is created at `build/simplewc`.

## Usage

```bash
./build/simplewc filename
```

Example:

```bash
./build/simplewc input.txt
```

Output:

```text
2 5 24 input.txt
```

The output represents:

- Number of new lines
- Number of words
- Number of bytes
- Filename

## Tests

Run all tests:

```bash
make test
```

Run only unit tests:

```bash
make test-unit
```

Run only functional tests:

```bash
make test-functional
```

## Clean

Remove build files:

```bash
make clean
```

## Project Structure

```text
simplewc/
├── src/
│   ├── main.c
│   ├── simplewc.c
│   └── simplewc.h
├── tests/
│   ├── harness.c
│   ├── harness.h
│   ├── test_str.c
│   ├── test_file.c
│   └── functional