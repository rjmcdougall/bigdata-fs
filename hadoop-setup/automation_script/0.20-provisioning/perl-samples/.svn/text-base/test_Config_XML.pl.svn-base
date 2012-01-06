#!/usr/bin/perl -w
use strict;
use warnings;
push (@INC , ".");
use MyVI;

print("\nB4 test cfg_XML\n");
my $cfg_XML = Config_XML->new('./config.xml');
print $cfg_XML->getOpt('url')."\n";
print $cfg_XML->getOpt('username')."\n";
print $cfg_XML->getOpt('password')."\n";
print $cfg_XML->getOpt('template_url')."\n";
print $cfg_XML->getOpt('template_username')."\n";
print $cfg_XML->getOpt('template_password')."\n";
print $cfg_XML->getOpt('template_hadoop_path')."\n";
print $cfg_XML->getOpt('data_center')."\n";
print $cfg_XML->getOpt('name_scheme')."\n";
print "test undef\n";
print $cfg_XML->getOpt('not_exist');
print("\nafter test cfg_XML\n");
1;
