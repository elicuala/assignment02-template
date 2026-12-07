dir="Testcases/Final Submission Test Cases"
pass=0
fail=0
for input in "$dir"/*-input.txt; do
    expected="${input%-input.txt}-output.txt"
    if ./assg < "$input" | diff - "$expected" > /dev/null; then
        echo "PASS $(basename "$input")"
        pass=$((pass + 1))
    else
        echo "FAIL $(basename "$input")"
        fail=$((fail + 1))
    fi
done
echo "$pass passed, $fail failed"
