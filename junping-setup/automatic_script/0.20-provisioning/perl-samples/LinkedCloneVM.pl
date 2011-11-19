#!/usr/bin/perl -w
use VMware::VIRuntime;
use strict;

my $vm_name_source = "template";
my $vm_name_dest = "cloneVM";
my $vc_url="https://10.117.8.191/sdk";
my $vc_user="administrator";
my $vc_passwd="ca\$hc0w";

&connect(url => $vc_url, username => $vc_user, password => $vc_passwd);


my $vm_source_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                        filter => {'name' => "$vm_name_source"});



#########################################
#create VM snapshots here.
my $sname = "template-snapshot";
$vm_source_view->CreateSnapshot(name => $sname,
                            description => 'Snapshot created for virtual machine: '
                                           . $vm_name_source,
                            memory => 0,
                            quiesce => 0);


#print $vm_source_view."\n";

#Select host randomly.
my $host_views = Vim::find_entity_views(view_type => 'HostSystem');
my $index  = rand(@$host_views);
print "Index is: ".$index."\n";
my $host_dest_view =  $host_views->[$index];
print "Selected host is: ".$host_dest_view->name."\n";


#Get Resource Pool
my $comp_res_view = Vim::get_view(mo_ref => $host_dest_view->parent);
my $datastore_mor_array=$host_dest_view->datastore;
my $datastores = Vim::get_views(mo_ref_array => $datastore_mor_array);

my $datastore_mof = undef;
foreach (@$datastores){
	print "datastore: ".($_->summary->name)." accessible: ".$_->summary->accessible."\n";
	if ($_->summary->accessible) {
		$datastore_mof = $_->{mo_ref};

	}	 
}

my $relocate_spec = VirtualMachineRelocateSpec->new(
        datastore => $datastore_mof,
        host => $host_dest_view,
        pool => $comp_res_view->resourcePool,
        diskMoveType => "createNewChildDiskBacking");
#$relocate_spec->diskMoveType = undef;

#this is a linked clone!!!
my $clone_spec = VirtualMachineCloneSpec->new(
        powerOn => 0,
        template => 0,
        location => $relocate_spec,
        snapshot => $vm_source_view->snapshot->currentSnapshot);

 $vm_source_view->CloneVM(folder => $vm_source_view->parent,
                      name => $vm_name_dest,
                      spec => $clone_spec);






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
