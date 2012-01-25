#!/usr/bin/env Rscript

args <- commandArgs(trailingOnly = TRUE)
inputfile <- args[1]
iotmp<-read.csv(inputfile)
#print ("Total IO")
#sum(io$bytes)
#list(io$path1, io$bytes)
#table(io$path1,io$syscall, io$bytes, io$offset, io$lat)
#paths<-io$path1
#bytes<-io$bytes
#tapply(paths, bytes, sum)

#iotmp2 <- subset(iotmp, iotmp$bytes > 0 & grep("socket", iotmp$path1, invert=T, value=T))

iotmp2 <- subset(iotmp, !grepl("socket", iotmp$path1))
io<-subset(iotmp2, iotmp2$bytes > 0 & iotmp2$bytes < 100000000)

write_sc<-c("sendfile_to", "write")
read_sc<-c("sendfile_from", "read")
io$isread<-match(io$syscall, read_sc, nomatch = 0)
io$iswrite<-match(io$syscall, write_sc, nomatch = 0)

h<-hist(io$bytes[io$bytes > 0], plot= FALSE, breaks=c(0,2^(0:(round(log(base=2,max(io$bytes)))+1))))
iosizes<-data.frame(h$breaks[-c(1)], h$count)
colnames(iosizes)<-c("iosize","count")
iosizes$totalbytes<-iosizes$iosize * iosizes$count
iosizes$percent<- round(iosizes$totalbytes / sum(iosizes$totalbytes) * 100)

pdf('iocounts.pdf')
par(las=2)
barplot(h$counts,names.arg=iosizes$iosize, xlab="I/O Size Bucket", ylab="Number of I/Os")
dev.off()

pdf('iobytes.pdf')
par(las=2)
barplot(iosizes$totalbytes,names.arg=iosizes$iosize, xlab="I/O Size Bucket", ylab="Bytes")
dev.off()

write.table(iosizes,file="iosizes.csv", sep=",",row.names=F)

# Reads Only
h<-hist(io$bytes[io$bytes > 0 & io$isread > 0], plot= FALSE, breaks=c(0,2^(0:(round(log(base=2,max(io$bytes)))+1))))
iosizes<-data.frame(h$breaks[-c(1)], h$count)
colnames(iosizes)<-c("iosize","count")
iosizes$totalbytes<-iosizes$iosize * iosizes$count
iosizes$percent<- round(iosizes$totalbytes / sum(iosizes$totalbytes) * 100)

pdf('iocounts_r.pdf')
par(las=2)
barplot(h$counts,names.arg=iosizes$iosize,xlab="Read I/O Size Bucket", ylab="Number of I/Os")
dev.off()

pdf('iobytes_r.pdf')
par(las=2)
barplot(iosizes$totalbytes,names.arg=iosizes$iosize,xlab="Read I/O Size Bucket", ylab="Bytes")
dev.off()

write.table(iosizes,file="iosizes_r.csv", sep=",",row.names=F)

# Writes Only
h<-hist(io$bytes[io$bytes > 0 & io$iswrite > 0], plot= FALSE, breaks=c(0,2^(0:(round(log(base=2,max(io$bytes)))+1))))
iosizes<-data.frame(h$breaks[-c(1)], h$count)
colnames(iosizes)<-c("iosize","count")
iosizes$totalbytes<-iosizes$iosize * iosizes$count
iosizes$percent<- round(iosizes$totalbytes / sum(iosizes$totalbytes) * 100)

pdf('iocounts_w.pdf')
par(las=2)
barplot(h$counts,names.arg=iosizes$iosize,xlab="Write I/O Size Bucket", ylab="Number of I/Os")
dev.off()

pdf('iobytes_w.pdf')
par(las=2)
barplot(iosizes$totalbytes,names.arg=iosizes$iosize,xlab="Write I/O Size Bucket", ylab="Bytes")
dev.off()

write.table(iosizes,file="iosizes_w.csv", sep=",",row.names=F)



