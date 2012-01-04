#!/bin/bash

ANALYZER="`dirname $0`/filetrace.pl"
ANALYZE_INPUT="/rmc/hadoop/incoming/io_datanode_teragen.log"
ANALYZE_DIR="`echo $ANALYZE_INPUT| sed 's/\.[a-z][a-z]*$//'`_out"
OUT_ALLIO=$ANALYZE_DIR/"allio.csv"
OUT_LOGICALIO=$ANALYZE_DIR/"logicalio.csv"
OUT_IO_SIZES=$ANALYZE_DIR/"iosizes.txt"
OUT_IO_SIZESPERFILE=$ANALYZE_DIR/"iosizesperfile.txt"
OUT_IO_PERFILE=$ANALYZE_DIR/"ioperfile.txt"

if [ -d $ANALYZE_DIR ]
then
	echo "Warning: $ANALYZE_DIR exists"
else
	echo -n "mkdir $ANALYZE_DIR"
	mkdir $ANALYZE_DIR
	
	RET=$?
	if [ $RET -gt 0 ]
	then
		echo " failed: $RET"
		exit 1
	else
		echo ""
	fi
fi

if [ ! -x $ANALYZER ]
then
	 echo "$ANALYZER not found or executable"
	 exit 1
fi


$ANALYZER $ANALYZE_INPUT >$OUT_ALLIO

grep LOGICALIO $OUT_ALLIO >$OUT_LOGICALIO


ls -l $ANALYZE_DIR

