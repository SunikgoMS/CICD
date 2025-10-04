#!/bin/bash
files="test1 test2 test3 empty_file"
none="case_none"
options="b e n s t -number-nonblank -number -squeeze-blank"

NUMBER=0
SUCCESS=0
FAIL=0

LEAK_COUNTER=0
COUNTER=0

printf "" > all_run_tests

for file in $files
do
    printf "diff <(./../s21_cat %s) <(cat %s)" $file $file
    printf "diff <(./../s21_cat %s) <(cat %s)" $file $file >> all_run_tests
    DIFF="$(diff <(./../s21_cat $file) <(cat $file))"
    vg_checking $file
    (( NUMBER++ ))
    if [ "$DIFF" == "" ]
    then
        (( SUCCESS++ ))
        printf "Test number %3d\tSUCCESS: cat %s\n\n" $NUMBER $file
    else
        (( FAIL++ ))
        printf "Test number %3d\tFAIL: cat %s\n\n" $NUMBER $file
    fi
done

for file in $files
do
    for option in $options
        do
        printf "diff <(./../s21_cat -%s %s) <(cat -%s %s)" $option $file $option $file
        printf "diff <(./../s21_cat %s) <(cat %s)" $option $file $option $file >> all_run_tests
        DIFF="$(diff <(./../s21_cat -$option $file) <(cat -$option $file))"
        vg_checking $file
        (( NUMBER++ ))
        if [ "$DIFF" == "" ]
        then
            (( SUCCESS++ ))
            printf "Test number %3d\tSUCCESS: cat -%s %s\n\n" $NUMBER $option $file
        else
            (( FAIL++ ))
            printf "Test number %3d\tFAIL: cat -%s %s\n\n" $NUMBER $option $file
        fi
        done
done

printf "\nTesting non-existant file 'case_none'\n\n"

DIFF="$(diff -a <(./../s21_cat case_none) <(cat case_none))"
vg_checking $none
(( NUMBER++ ))
if [ "$DIFF" == "" ]
then
    (( SUCCESS++ ))
    printf "\nTest number %3d\tSUCCESS: cat -%s\n\n" $NUMBER $none
else
    (( FAIL++ ))
    printf "\nTest number %3d\tFAIL: cat -%s\n\n" $NUMBER $none
fi

printf "NUMBER OF TESTS:\t%3d\n" $COUNTER
printf "RESULTS: | FAIL  = %d | SUCCESS = %d |\n" $FAIL $SUCCESS
printf "         | LEAKS = %d |\n" $LEAK_COUNTER
