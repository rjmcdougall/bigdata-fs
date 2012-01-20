#!/usr/bin/perl -w
#
# Copyright 2006 VMware, Inc.  All rights reserved.
#
# This script allows users to create, resize, poweron/poweroff a vm cluster. Each operation requires
# certain parameters to be specified.
# Examples:
# ./vhadoop-scripts.pl --operation=test --cluster_conf=config.xml

# ./vhadoop-scripts.pl --operation=list --cluster_conf=config.xml
# ./vhadoop-scripts.pl --operation=create --cluster_conf=config.xml
# ./vhadoop-scripts.pl --operation=resize --num_vms=4 --cluster_conf=config.xml
#
# ./vhadoop-scripts.pl --operation=poweron --cluster_conf=config.xml
# ./vhadoop-scripts.pl --operation=poweroff --cluster_conf=config.xml
# ./vhadoop-scripts.pl --operation=shutdown --cluster_conf=config.xml
#
# ./vhadoop-scripts.pl --operation=deploy --cluster_conf=config.xml

use strict;
use warnings;
push (@INC , ".");
use MyVI;
use POSIX qw/strftime/;

print "Start Time: ";
print strftime('%D %T',localtime)."\n"; ## outputs 12/17/08 10:08:35

our %vm_ip_map = ();
my %opts = (
   'operation' => {
      type => "=s",
      help => "The operation to perform on the cluster",
      required => 1,
   },
   'cluster_conf' => {
      type => "=s",
      help => "cluster config file",
      required => 1,
   },
   'num_vms' => {
      type => "=s",
      help => "num of vms in cluster",
      required => 0,
   },
);

Opts::add_options(%opts);
Opts::parse();
STDOUT->autoflush(1);

my $filename = Opts::get_option('cluster_conf');
my $cfg_xml = Config_XML->new($filename);

my $url = $cfg_xml->getOpt('url');
#print $url,"\n";

my $username = $cfg_xml->getOpt('username');
#print $username,"\n";

my $password =  $cfg_xml->getOpt('password');
#print $password,"\n";

my $template_url = $cfg_xml->getOpt('template_url');
#print $template_url, "\n";

my $name_template = $cfg_xml->getOpt('name_template');
#print $name_template, "\n";

my $vc = VC->new(url => $url, username => $username, password => $password);
$vc->connect();
my $cluster = Cluster->new(vc => $vc, vm_template => $template_url, name_template => $name_template);

sub main {
    my $operation = Opts::get_option('operation');
    my $num_vms = Opts::get_option('num_vms');
    if($operation eq 'list'){
        print $cluster->repr();
    } elsif($operation eq 'create'){
        $cluster->resize(num_vms => $num_vms);
    } elsif($operation eq 'resize' || $operation eq 'provision'){
        $cluster->fast_provision(num_vms => $num_vms);
    } elsif ($operation eq 'one_click_provision'){
        $cluster->fast_provision(num_vms => $num_vms);
        $cluster->poweron();
        print ("Wait vmtools startup ...\n");
        $cluster->deploy(); 
    } elsif($operation eq 'elastic_provision'){
        
        $cluster->fast_provision(num_vms => 4);
        $cluster->poweron();
        print ("Wait vmtools startup ...\n");
        $cluster->deploy(); 

        # add more offline VMs.
        my $added_vms = $num_vms + 4;
        $cluster->fast_provision(num_vms => $added_vms);
        #$cluster->poweron();

    } elsif($operation eq 'poweron'){
        $cluster->poweron();
    } elsif($operation eq 'poweroff'){
        $cluster->poweroff();
    } elsif($operation eq 'shutdown'){
        $cluster->shutdown();
    } elsif($operation eq 'deploy'){
	$cluster->deploy();
    } elsif($operation eq 'test'){
	$cluster->test();
    } elsif ($operation eq 'destroy'){
	$cluster->poweroff();
	$cluster->resize(num_vms => 0);
    } elsif ($operation eq 'redeploy'){ 
        #cleanup first
	$cluster->poweroff();
	$cluster->resize(num_vms => 0);
        #deploy a new one
        $cluster->fast_provision(num_vms => $num_vms);
        $cluster->poweron();
        print ("Wait vmtools startup ...\n");
        $cluster->deploy();
    } else {
        die "\nInvalid argument --operation: '$operation'";
    }
}
main();
$vc->disconnect();
print "Stop time: ";
print strftime('%D %T',localtime)."\n"; ## outputs 12/17/08 10:08:35
