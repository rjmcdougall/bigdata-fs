#!/bin/sh

export LD_LIBRARY_PATH=:../trpc:../trpc:../trpc
umount -f /mnt/bdfs
chmod 777 /mnt/bdfs
#./bdfs_fuse -p 8000 /mnt/b -d 
./bdfs_fuse -p 8000 /mnt/bdfs 
