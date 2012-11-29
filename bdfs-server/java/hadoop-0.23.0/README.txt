BDFS client for Hadoop 0.23
===========================

This directory contains the sources for building a BDFS client that is compatible with Hadoop 0.23

To build an environment where the code can be compiled and executed, please import the following files into a new Java project in eclipse :
   * Sources listed in additional_source.txt, also available under http://engweb.eng.vmware.com/~rbhat/hadoop_java_client/hadoop23_sources.tar.gz
     The file lists the suggested folder name and location (from within the Hadoop 0.23 source) from which the source is included
   * Jars listed under lib/jar_list.txt, also available under http://engweb.eng.vmware.com/~rbhat/hadoop_java_client/hadoop23_build_jars.tar.gz
   * BdfsSrc from this directory
   * Files from Git (as referenced in files_from_git.txt) should go into the the locations specified in files_from_git.txt (overwrite files under the source in (1) with files in this directory in case of conflicts). The "Dest Folder" in files_from_git.txt should match the suggested folder name in additional_source.txt. The file should be place in the path (as specified in files_from_git.txt) underneath that folder.

Build the bdfs sources by running "make" under bdc-core1/bdfs-server.
If this is the first instance of running the BDFS server (bdc-core1/bdfs-server/src/bdfs_server), please initialize the cassandra schema prior to running the bdfs_server binary.
   * Start cassandra-cli
   * If this is a new instance of cassandra, execute the command "create keyspace BDFS;"
   * Execute the command "use BDFS;"
   * Paste the text from bdc-core1/bdfs-server/cassandra/setupdb

Run "bdfs_server" binary and note down the printed port number.

Create a "test.txt" file with text that you would like run the Hadoop WordCount.java on.

Run "bdfs_client -p bdfs-server-port#" to start the (C++) bdfs_client.

In the client's UI, run the following set of commands:

- createobj obj1 65536 1024
- mkdir /x
- cpin <absolute_path>/test.txt /x/p2
- ls /x
- cat /x/p2
- exit

Run the eclipse project as a Java application. 

