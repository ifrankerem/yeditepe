#!/bin/bash

if [ -d $1 ]
then
	echo "$1 already exist"
else
	mkdir -p $1/scripts
	mkdir -p $1/output
	touch $1/notes.txt
	echo "Lab: $1 " > $1/notes.txt
	echo "Date: $(date +%Y-%m-%d)" >> $1/notes.txt
	ls $1
fi

