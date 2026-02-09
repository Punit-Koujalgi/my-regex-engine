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
  - `{<int>}`: Matches exact <int> times
  - `{<int1>, <int2>}`: Matches min <int1> times and max <int2> times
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

#### Basic Examples

1. **Read from Stdin:**
   ```bash
   echo "apple pie" | ./grep -E "apple"
   ```

2. **Read from File:**
   ```bash
   ./grep -E "er{2}y" fruits-2.txt
   ```

3. **Wildcard Pattern:**
   ```bash
   echo "cat and dog" | ./grep -E "c.t"
   # Matches: cat
   ```

#### Quantifier Examples (with `{}`)

4. **Exact Count - `{n}`:**
   ```bash
   echo "hello heeello heeeello" | ./grep -E "he{3}llo"
   # Matches: heeeello (exactly 3 'e's)
   ```

5. **Minimum Count - `{n,}`:**
   ```bash
   echo "goood goooood gooooood" | ./grep -E "go{3,}d"
   # Matches: goood, goooood, gooooood (3 or more 'o's)
   ```

6. **Range Count - `{n,m}`:**
   ```bash
   echo "aaah aaaah aaaaah" | ./grep -E "a{2,4}h"
   # Matches: aaah, aaaah, aaaaah (2 to 4 'a's)
   ```

7. **Digit Patterns:**
   ```bash
   echo "Phone: 123-4567" | ./grep -E "\d{3}-\d{4}"
   # Matches: 123-4567 (3 digits, dash, 4 digits)
   ```

#### Capture Group Examples

8. **Basic Capture:**
   ```bash
   echo "the cat in the hat" | ./grep -E "(cat)"
   # Matches and captures: cat
   ```

9. **Multiple Captures:**
   ```bash
   echo "John Doe" | ./grep -E "(\w+) (\w+)"
   # Captures: "John" in group 1, "Doe" in group 2
   ```

10. **Capture with Alternation:**
    ```bash
    echo "I have a cat" | ./grep -E "(cat|dog)"
    # Matches: cat
    echo "I have a dog" | ./grep -E "(cat|dog)"
    # Matches: dog
    ```

#### Backreference Examples

11. **Simple Backreference:**
    ```bash
    echo "hello hello" | ./grep -E "(\w+) \1"
    # Matches: hello hello (same word repeated)
    ```

12. **HTML Tag Matching:**
    ```bash
    echo "<div>content</div>" | ./grep -E "<(\w+)>.*</\1>"
    # Matches: <div>content</div> (matching opening and closing tags)
    ```

13. **Duplicate Word Detection:**
    ```bash
    echo "the the book" | ./grep -E "(\w+) \1"
    # Matches: the the (detects duplicate words)
    ```

14. **Pattern Repetition:**
    ```bash
    echo "abcabc" | ./grep -E "([a-z]{3})\1"
    # Matches: abcabc (3 letters repeated)
    ```

#### Complex Combined Examples

15. **Email-like Pattern:**
    ```bash
    echo "user@example.com" | ./grep -E "\w+@\w+\.\w{2,}"
    # Matches: user@example.com
    ```

16. **Repeated Groups with Quantifiers:**
    ```bash
    echo "ababab" | ./grep -E "(ab){3}"
    # Matches: ababab (pattern 'ab' repeated 3 times)
    ```

17. **Nested Patterns:**
    ```bash
    echo "color or colour" | ./grep -E "colou?r"
    # Matches both: color and colour
    ```

18. **Word Boundaries with Captures:**
    ```bash
    echo "test123test123" | ./grep -E "(\w+\d+)\1"
    # Matches: test123test123 (captures and repeats pattern with digits)
    ```

### Testing
A test script `test.sh` to verify the functionality of the engine.
```bash
./test.sh
```
