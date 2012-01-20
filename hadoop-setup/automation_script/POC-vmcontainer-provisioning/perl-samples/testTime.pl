#!/usr/bin/perl
#use DATE;

#$now=time;

use POSIX qw/strftime/;

print strftime('%D %T',localtime)."\n"; ## outputs 12/17/08 10:08:35
#print UnixDate($now, "%Y-%M-%D %H:%M:%S")."\n";
