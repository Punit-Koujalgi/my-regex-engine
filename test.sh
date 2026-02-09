#!/usr/bin/env bash

# Build the project
rm -rf build
rm -f grep
mkdir build
cd build
cmake ..
make
cp grep ..
cd ..

echo
echo "Running Regex Engine Tests"
echo "--------------------------"

pass_count=0
fail_count=0

run_test() {
  local desc="$1"
  local input="$2"
  local flags="$3"
  local pattern="$4"
  local expected="$5"

  echo -n "$desc ... "
  
  # Run the grep command
  output=$(echo "$input" | ./grep $flags "$pattern")
  exit_code=$?
  
  # Normalize output (trim whitespace)
  output=$(echo "$output" | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//')
  expected=$(echo "$expected" | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//')

  if [ "$output" == "$expected" ]; then
    echo "✅ Passed"
    ((pass_count++))
  else
    echo "❌ Failed"
    echo "   Input:    $input"
    echo "   Pattern:  $pattern"
    echo "   Expected: <$expected>"
    echo "   Actual:   <$output>"
    ((fail_count++))
  fi
}

# 1. Basic Character Matching
run_test "Basic char match" "apple" "-E" "a" "a"
run_test "Unmatched char" "apple" "-E" "z" ""

# 2. Dot (.) Wildcard
run_test "Dot match" "cat" "-E" "c.t" "cat"
run_test "Dot match middle" "cota" "-E" "c.t" "cot"

# 3. Character Classes (\d, \w)
run_test "Digit match" "number 123" "-E" "\\d" "1
2
3"
run_test "Word char match" "a1_" "-E" "\\w" "a
1
_"

# 4. Anchors (^, $)
run_test "Start anchor match" "banana" "-E" "^ban" "ban"
run_test "Start anchor no match" "apple banana" "-E" "^ban" ""
run_test "End anchor match" "apple" "-E" "le$" "le"
run_test "End anchor no match" "apples" "-E" "le$" ""

# 5. Quantifiers (*, +, ?)
run_test "Zero or more (*)" "aaab" "-E" "a*" "aaa"
run_test "One or more (+)" "aaab" "-E" "a+" "aaa"
run_test "Zero or one (?)" "color" "-E" "u?" "" # matches empty string at start, then each char? or logic might adhere to matching empty string
run_test "Zero or one (?) match" "colour" "-E" "colou?r" "colour"
run_test "Zero or one (?) match 2" "color" "-E" "colou?r" "color"

# 6. Character Groups ([...])
run_test "Positive group" "apple" "-E" "[aeiou]" "a
e"
run_test "Negative group" "apple" "-E" "[^aeiou]" "p
p
l"

# 7. Alternation (|)
run_test "Alternation" "cat dog" "-E" "(cat|dog)" "cat
dog"

# 8. Capture Groups ((...))
run_test "Capture group" "apple" "-E" "(ap)" "ap"

# 9. Backreferences (\1, \2)
run_test "Backreference" "wowo" "-E" "(wo)\\1" "wowo"
run_test "Backreference 2" "apple" "-E" "(p)\\1" "pp"

echo "--------------------------"
echo "Tests matched: $pass_count"
echo "Tests failed:  $fail_count"

if [ $fail_count -eq 0 ]; then
  exit 0
else
  exit 1
fi
