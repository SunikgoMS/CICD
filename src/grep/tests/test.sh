#!/bin/bash
options="e i v c l n h f s o"
patterns="LENORE Long and"
files="test1 test2 reg_file empty_file"
none="case_none"

NUMBER=0
SUCCESS=0
FAIL=0

LEAK_COUNTER=0
COUNTER=0

printf "" > all_run_tests

for file in $files
do
    for option in $options
        do
        for pattern in $patterns
            do
            printf "diff -a <(./../s21_grep -%s %s %s) <(grep -%s %s %s)\n" $option $pattern $file $option $pattern $file
            printf "diff -a <(./../s21_grep -%s %s %s) <(grep -%s %s %s)\n" $option $pattern $file $option $pattern $file >> all_run_tests
            DIFF="$(diff -a <(./../s21_grep -$option $pattern $file) <(grep -$option $pattern $file))"
            vg_checking "$option" "$pattern" "$file"
            (( NUMBER++ ))
            if [ "$DIFF" == "" ]
            then
                (( SUCCESS++ ))
                printf "Test number %3d\tSUCCESS: grep -%s %s %s\n\n" $NUMBER $option $pattern $file
            else
                (( FAIL++ ))
                printf "Test number %3d\tFAIL: grep -%s %s %s\n\n" $NUMBER $option $pattern $file
            fi
            done
        done
done

printf "\nTesting non-existant file 'case_none'\n\n"

DIFF="$(diff -a <(./../s21_grep smth case_none) <(grep smth case_none))"
vg_checking $none
(( NUMBER++ ))
if [ "$DIFF" == "" ]
then
    (( SUCCESS++ ))
    printf "\nTest number %3d\tSUCCESS: grep smth -%s\n\n" $NUMBER $none
else
    (( FAIL++ ))
    printf "\nTest number %3d\tFAIL: grep smth -%s\n\n" $NUMBER $none
fi

printf "NUMBER OF TESTS:\t%3d\n" $COUNTER
printf "RESULTS: | FAIL  = %d | SUCCESS = %d |\n" $FAIL $SUCCESS
printf "         | LEAKS = %d |\n" $LEAK_COUNTER
