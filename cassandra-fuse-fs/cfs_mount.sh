#!/bin/bash

#
# Usage: ./fakefs_mount.sh /mount/point -f [ -s ]

# JDK 1.5 or greater HOME
JDK_HOME=${JAVA_HOME}

# FUSE library & headers base directory
FUSE_HOME=/usr

# CFS Dir
CFS_HOME=`pwd`

#for f in /usr/share/java/*.jar ${CFS_HOME}/lib/*.jar 
for f in ${CFS_HOME}/lib/*.jar 
do
        export cp=$cp:$f
done



LD_LIBRARY_PATH=./jni:$FUSE_HOME/lib $JDK_HOME/bin/java \
        $JAVA_OPTS \
        -classpath ${CFS_HOME}/build:$cp \
        -Dorg.apache.commons.logging.Log=fuse.logging.FuseLog \
        -Dfuse.logging.level=TRACE \
        -Dcom.sun.management.jmxremote org.apache.cassandra.cfs.CassandraFuse $*


