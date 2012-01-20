# Step by step for running hadoop provisioning script which base on vSphere 4.1 and hadoop 0.23.0

* Pre-condition: Have a vSphere 4.1 VC instance which manages several hosts. Setup a Linux OS (Redhat, Ubuntu, etc) with perl installed which we can call it hadoop provisioning platform (HPP).

* Install vSphere Perl SDK 4.1.0-254719.x86_64 and VIX API 1.8.1-207905.x86_64 (as well as vmrun) on HPP.

* Download a template VM from some place(inside VMware, you can login 10.117.8.58, which is under: /vmfs/volumes/datastore34/template203_1). Or you can select to install a template VM yourself with OS, hadoop distro, JVM, hadoop env setting and some simple tricky scripts (the later two should be figured out later). After you get the template VM, copy to one local datastore of each host and add to VC VM inventory.

* Update config.xml with your settings. Important settings are:
  - userName: VC userName
  - password: VC password
  - port: VC SDK URL
  - template: <url> string to identify hadoop template vm on each host
                <guestUserName> username for template VM
                <guestPassword> password for template VM
                <hadoop_path> the path to hadoop distro inside template VM
  - name_template: string to identify provisioned hadoop nodes.

* Now, you can run hadoop provisioning script:
  - Provision a hadoop cluster : ./vhadoop-scripts.pl --operation=one_click_provision --num_vms=4 --cluster_conf=config.xml
    It can also be divided into 3 steps:
    - Create hadoop nodes for a cluster: ./vhadoop-scripts.pl --operation=resize --num_vms=4 --cluster_conf=config.xml 
    - Power the cluster on: ./vhadoop-scripts.pl --operation=poweron --cluster_conf=config.xml
    - Deploy the cluster: ./vhadoop-scripts.pl --operation=deploy --cluster_conf=config.xml

  - Destory a hadoop cluster: ./vhadoop-scripts.pl --operation=destroy --cluster_conf=config.xml

* Once you have a cluster ready, you can start to play with it:
  - check web interface of hadoop: 
    - HDFS <NAME_NODE_IP>:50070
    - ResourceManager <RM_IP>:8088
  - If everything looks fine, you can start to play some sample hadoop jobs. Following is an terasort example:
 On any hadoop node(assume on ResourceManager), execute following commands:
 - $HADOOP_HOME/bin/hadoop jar hadoop-mapreduce-examples-0.23.0.jar teragen 10000000 hdfs://10.117.8.9:9000/tmp/indir-001
 - $HADOOP_HOME/bin/hadoop jar hadoop-mapreduce-examples-0.23.0.jar terasort hdfs://10.117.8.9:9000/tmp/indir-001 hdfs://10.117.8.9:9000/tmp/outdir-001

 First command will initiate a hadoop job called Teragen which will create 10 million line of random words, and store in HDFS under /tmp/indir-001 directory. Second command will execute terasort job on provisioned data in last command. When job running, you can observe one of slave nodes have JVM called something like: AppMaster by typing "jps". Also, you can watch the Yarn-Child process running by typing "ps-ef|grep java". 
