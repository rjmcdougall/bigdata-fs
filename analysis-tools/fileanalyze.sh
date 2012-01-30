#!/bin/bash

ANALYZE_INPUT="/rmc/hadoop/incoming/io_all_terasort.log"
ANALYZE_FILTER=",19865,"
#ANALYZE_FILTER=",11521,"
#ANALYZE_FILTER=",15694,"
#ANALYZE_FILTER=",15549,"
ANALYZE_FILTERNAME="reducer2"
PROGDIR="`dirname $0`"
ANALYZER="$PROGDIR/filetracevp.pl"
ANALYZE_DIR="`echo $ANALYZE_INPUT| sed 's/\.[a-z][a-z]*$//'`_${ANALYZE_FILTERNAME}_out"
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

cd $ANALYZE_DIR

if [ ! -x $ANALYZER ]
then
	 echo "$ANALYZER not found or executable"
	 exit 1
fi

if [ -n "$ANALZER_FILTER"]
then
	$ANALYZER $ANALYZE_INPUT | egrep ",syscall,|$ANALYZE_FILTER"  >$OUT_ALLIO
else
	$ANALYZER $ANALYZE_INPUT >$OUT_ALLIO
fi

egrep ",size,|LOGICALIO" $OUT_ALLIO >$OUT_LOGICALIO

grep -v LOGICAL  $OUT_ALLIO >${OUT_ALLIO}_notlogical


ls -l $ANALYZE_DIR

$PROGDIR/iosizes.R $OUT_LOGICALIO
mv iosizes.csv logicalio_iosizes.csv
mv iocounts.pdf logicalio_iocounts.pdf
mv iobytes.pdf logicalio_iobytes.pdf
#mv iosizes_r.csv logicalio_iosizes_r.csv
#mv iocounts_r.pdf logicalio_iocounts_r.pdf
#mv iobytes_r.pdf logicalio_iobytes_r.pdf
#mv iosizes_w.csv logicalio_iosizes_w.csv
#mv iocounts_w.pdf logicalio_iocounts_w.pdf
#mv iobytes_w.pdf logicalio_iobytes_w.pdf

$PROGDIR/iobyfile.R $OUT_LOGICALIO
mv iobypath.csv logicalio_iobypath.csv

$PROGDIR/iosizes.R ${OUT_ALLIO}_notlogical
mv iosizes.csv allio_iosizes.csv
mv iocounts.pdf allio_iocounts.pdf
mv iobytes.pdf allio_iobytes.pdf
mv iosizes_r.csv allio_iosizes_r.csv
mv iocounts_r.pdf allio_iocounts_r.pdf
mv iobytes_r.pdf allio_iobytes_r.pdf
mv iosizes_w.csv allio_iosizes_w.csv
mv iocounts_w.pdf allio_iocounts_w.pdf
mv iobytes_w.pdf allio_iobytes_w.pdf

$PROGDIR/iobyfile.R ${OUT_ALLIO}_notlogical
mv iobypath.csv allio_iobypath.csv

