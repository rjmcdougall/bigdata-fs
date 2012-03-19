#!/bin/sh

export LD_LIBRARY_PATH=:../trpc:../trpc:../trpc
umount -f /mnt/b
chmod 777 /mnt/b
./bdfs_fuse -p $1 /mnt/b -d 
