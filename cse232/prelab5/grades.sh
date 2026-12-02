#!/bin/bash

for i in 45 72 90 30 85
do
        if [ $i -ge 85 ]
        then
                echo "$i: AA"
        elif [ $i -ge 50 ]  &&  [ $i -le 84 ]
        then
                echo "$i: PASS"
        else
                echo "$i: Fail"
        fi
done
