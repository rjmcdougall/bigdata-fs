#!/usr/bin/env Rscript

args <- commandArgs(trailingOnly = TRUE)
inputfile <- args[1]
iotmp<-read.csv(inputfile)

iotmp2 <- subset(iotmp, !grepl("socket", iotmp$path1))
io<-subset(iotmp2, iotmp2$bytes > 0 & iotmp2$bytes < 100000000)

t<-tapply(io$bytes, io$path1, sum)
iobypath<- data.frame(rownames(t), t)
rownames(iobypath)<-(c())
#iobypath

colnames(iobypath)<-c("path","bytes")

sort.iobypath<- iobypath[order(-iobypath$bytes, na.last=TRUE) , ]

write.table(sort.iobypath,file="iobypath.csv", sep=",",row.names=F)

