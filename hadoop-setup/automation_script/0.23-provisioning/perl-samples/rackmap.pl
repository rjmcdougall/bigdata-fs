#!/usr/bin/perl -w
my $ip = $ARGV[0];
my %ip_list = (
    "10\.117\.8\.27" => "rack1",
    "10\.117\.8\.55" => "rack2",
    "127\.0\.0\.1" => "rack3",);

if ($ip_list{$ip}){
    print $ip_list{$ip}."\n";
} else {
 print "rack0\n";
}
