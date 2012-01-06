#!/usr/bin/perl -w
use VMware::VIRuntime;
use strict;

my $vm_name_source = "HadoopNode--thin";
my $vm_name_dest = "cloneVM";
my $vc_url="https://10.117.8.191/sdk";
my $vc_user="administrator";
my $vc_passwd="ca\$hc0w";

#my @vm_names=qw /template template1/;

#&connect(url => $vc_url, username => $vc_user, password => $vc_passwd);

#my %opts = (
#    entity => {
#        type => "=s",
#        varialbe => "VI_ENTITY",
#        HELP => "ManagedEntity type: HostSystem, etc",
#        required => 1,
#    },
#);

#Opts::parse();
#Opts::validate();

&connect(url => $vc_url, username => $vc_user, password => $vc_passwd);

#my $entity_type = Opts::get_option('entity');
my $host_views = Vim::find_entity_views(view_type => "HostSystem");
# Process the findings and output to the console
foreach my $host_view (@$host_views) {
    my $host_name = $host_view->name;
    my $host_vm_views = Vim::get_views(mo_ref_array=>$host_view->vm);
    #   my $vms = get_entities(view_type => 'VirtualMachine', obj => $_);
    #my $flag=0;
        

        my $netMgr = Vim::get_view(mo_ref => $host_view->configManager->networkSystem);
        my @physicalNicHintInfo = $netMgr->QueryNetworkHint();
        my $rack_name;
        foreach (@physicalNicHintInfo){
            foreach ( @{$_} ){
            my $device = $_->device;
            #my @named_networks = $_->network;
            my $cdp_info = $_->connectedSwitchPort;
            #my $lldp_info = $_->lldpInfo;
            

            my $device_name = $_->device;
            # A simplified way for quick demo to limit network nic to vmnic6 or vmnic7
            # Should have a vnic =>pnic mapping here. 
            if (defined $cdp_info && (($device eq "vmnic6") || ($device eq "vmnic7"))) {
                my $device_id = $cdp_info->devId;
                #my $network_name = $named_networks[0]->network;          
                #print "CDP: $vm_name==>$host_name ==> $device ==> $device_id\n" if defined $device_id;
                $rack_name = $device_id;
	    }
 
            #if (defined $lldp_info) {
            #    my $chassis_id = $lldp_info ->chassisId;
            #    print "LLDP: $host_name ==> $device ==> $chassis_id\n" if defined $chassis_id;
            #}
            #print "$entity_view->name ==> $device_id\n" if defined $device_id;
           }
       }

       foreach (@$host_vm_views) {
            $_ = $_->name;
            if (/hadoop/ && defined $rack_name) {		
              print "$_ $rack_name\n";
            }
       }
}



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
