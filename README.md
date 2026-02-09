# My Regex Engine

## Description
This is a custom regex engine implementation in C++ that emulates the behavior of `grep`. It supports searching for patterns within files or standard input and outputting the matching text. The engine implements a backtracking recursive descent parser and matcher.

## Features
The regex engine supports the following features:
- **Literals**: Matches exact characters (e.g., `apple`).
- **Wildcard**: `.` matches any single character.
- **Character Classes**:
  - `\d`: Matches any digit.
  - `\w`: Matches any word character (alphanumeric + underscore).
- **Anchors**:
  - `^`: Matches the start of the line.
  - `$`: Matches the end of the line.
- **Quantifiers**:
  - `*`: Matches 0 or more occurrences.
  - `+`: Matches 1 or more occurrences.
  - `?`: Matches 0 or 1 occurrence.
  - `Count`: Custom quantifier (internal usage).
- **Character Groups**:
  - `[...]`: Matches any character in the set (e.g., `[abc]`).
  - `[^...]`: Matches any character NOT in the set (e.g., `[^abc]`).
- **Alternation**: `|` matches either the pattern on the left or the right (e.g., `cat|dog`).
- **Capture Groups**: `(...)` captures matched text for backreferencing.
- **Backreferences**: `\1` through `\9` match the same text as matched by the corresponding capture group.

## Build and Execution
### Prerequisites
- CMake (version 3.10 or higher)
- Make
- C++ Compiler (supporting C++17)

### Building
```bash
mkdir build
cd build
cmake ..
make
```
This will compile the project and create a `grep` executable in the `build` directory.

### Running
You can run the `grep` executable similarly to the standard grep command.

**Usage:**
```bash
./grep -E "pattern" [file...]
```

**Examples:**

1. **Read from Stdin:**
   ```bash
   echo "apple pie" | ./grep -E "apple"
   ```

2. **Read from File:**
   ```bash
   ./grep -E "\d+" numbers.txt
   ```

3. **Complex Pattern:**
   ```bash
   echo "cat and dog" | ./grep -E "cat|dog"
   ```

### Testing
A test script `test.sh` is provided to verify the functionality of the engine.
```bash
./test.sh
```
