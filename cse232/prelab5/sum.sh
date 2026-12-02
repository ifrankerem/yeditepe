#!/bin/bash

x=0
for i in $(seq 1 $1)
do
	x=$((x + i))	
done

echo "Sum = $x"

