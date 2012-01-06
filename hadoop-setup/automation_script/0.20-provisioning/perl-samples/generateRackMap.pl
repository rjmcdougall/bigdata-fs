#!/usr/bin/perl -w
use VMware::VIRuntime;
use strict;

my $vm_name_source = "HadoopNode--thin";
my $vm_name_dest = "cloneVM";
my $vc_url="https://10.117.8.191/sdk";
my $vc_user="administrator";
my $vc_passwd="ca\$hc0w";


&connect(url => $vc_url, username => $vc_user, password => $vc_passwd);

#my $entity_type = Opts::get_option('entity');

my $rack_ip_file = './rackmap-1.pl';
my $rack_map_string = "#!/usr/bin/perl \n"
                     ."my \$ip = \$ARGV[0];\n"
                     ."my %ip_list = (";
                #my $tmp_rsa_file = './tmp/rsa_key.pub';
                #my $tmp_rsa_key;
                # Read content from all configuration files

                open(RACK_IP_MAP,">",$rack_ip_file);
                #print(RACK_IP_MAP "#!/usr/bin/perl \n");
                




my $host_views = Vim::find_entity_views(view_type => "HostSystem");
# Process the findings and output to the console
foreach my $host_view (@$host_views) {
    my $host_name = $host_view->name;
    my $host_vm_views = Vim::get_views(mo_ref_array=>$host_view->vm);
        

        my $netMgr = Vim::get_view(mo_ref => $host_view->configManager->networkSystem);
        my @physicalNicHintInfo = $netMgr->QueryNetworkHint();
        my $rack_name;
        foreach (@physicalNicHintInfo){
            foreach ( @{$_} ){
            my $device = $_->device;
            my $cdp_info = $_->connectedSwitchPort;
            

            my $device_name = $_->device;
            if (defined $cdp_info && (($device eq "vmnic6") || ($device eq "vmnic7"))) {
                my $device_id = $cdp_info->devId;
                $rack_name = $device_id;
	    }
 
           }
       }

       foreach (@$host_vm_views) {
            my $guest_info = $_->guest;
            my $vm_ip = $guest_info->ipAddress;
            $_ = $_->name;

            if (/hadoop/ && defined $rack_name) {		
              #print (RACK_IP_MAP "$vm_ip $rack_name\n");
              $rack_map_string .="\n\"$vm_ip\" => \"rack-"."$rack_name\",";
            }
       }

}

       $rack_map_string.=");\n";
       $rack_map_string.="if (\$ip_list{\$ip}){\n".
       "print \$ip_list{\$ip}\.\"\\n\";\n".
       "} else {\n".
       "print \"rack0\\n\";\n".
       "}\n";

       print (RACK_IP_MAP "$rack_map_string\n");

       close(RACK_IP_MAP);
       chmod 755, $rack_ip_file; 

&disconnect();



sub connect {
    my %args = @_;
    my ($url, $username, $password) = @args{"url","username","password"};
    print "URL: ".$url."\n";
    Opts::set_option('url', $url);
    Opts::set_option('username', $username);
    Opts::set_option('password', $password);
    Opts::validate();
    Util::connect();
}


sub disconnect {
    my ($self, %args) = @_;
    Util::disconnect();
}
