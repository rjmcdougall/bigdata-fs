#!/usr/bin/env Rscript

args <- commandArgs(trailingOnly = TRUE)
inputfile <- args[1]
io<-read.csv(inputfile)

sum(t[complete.cases(t)])


