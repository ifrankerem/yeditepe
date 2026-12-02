#!/bin/bash

x=$1
y=$1
i=1
if [ $2 -eq 0 ]
then
	echo "$1 ^ $2 = $i"
else

while [ $i -lt $2 ]
do
	x=$((x*y))
	i=$((i+1))
done
	echo "$1 ^ $2 = $x"
fi
