#!/usr/bin/perl -w
#unshift (@INC,"/usr/lib/perl/5.8.8");
use 5.0;
use strict;
use warnings;
use XML::LibXML;

my $parser = XML::LibXML->new();
my $doc = $parser->parse_file("./config.xml");

my $root = 'cluster';

my $cluster_name = $doc->find("/$root/name");
print('name -> '.$cluster_name."\n");
print('userName -> '.$doc->find("/$root/userName")."\n");
print('password -> '.$doc->find("/$root/password")."\n");
print('dataCenter -> '.$doc->find("/$root/dataCenter")."\n");
print('port -> '.$doc->find("/$root/port")."\n");
my %template_hash;
my @template_nodes = $doc->findnodes("/$root/templates/template");
foreach  (@template_nodes){
	print("  name -> ".$_->find('./name')."\n  url -> ".$_->find('./url')."\n");
	$template_hash{$_->find("./name")}=$_->find("./url");
}
while(my($key,$value)=each(%template_hash)){
	print ($key." ->  ".$value."\n");
}

print("another method to get template:\n");
my $template_master_url = $doc->find("/$root/templates/template[name/text()='masterNode']/url");
print("masterNode/url -> $template_master_url\n");
my $template_slave_url = $doc->find("/$root/templates/template[name='slaveNode']/url");
print("slaveNode/url -> $template_slave_url\n");


