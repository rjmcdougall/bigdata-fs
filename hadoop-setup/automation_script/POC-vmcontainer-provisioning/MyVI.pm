#!/usr/bin/perl -w
#
# Copyright 2006 VMware, Inc.  All rights reserved.
#
require Exporter;
use strict;
use warnings;
use XML::LibXML;
use VMware::VIRuntime;

##################################################################################

package VC;

sub new {
    my ($class, %args) = @_;
    my $self = \%args;
    
    bless $self, $class;
    return $self;
}

sub connect {
    my ($self, %args) = @_;
    Opts::set_option('url', $self->{'url'});
    Opts::set_option('username', $self->{'username'});
    Opts::set_option('password', $self->{'password'});
    Opts::validate();
    Util::connect();
}

sub disconnect {
    my ($self, %args) = @_;
    Util::disconnect();
}

sub vmrun {
    my ($self, %args) = @_;
    my ($vm_name, $operation_type, $rest_args) = @args{'vm_name', 'operation_type', 'rest_args'};
    my ($url, $username, $password) = ($self->{'url'}, $self->{'username'}, $self->{'password'});

    $url =~ /(.*)\/vimService/;
    $url = $1;
    my $cfg_XML = Config_XML->new('./config.xml');
    my $guest_username = $cfg_XML->getOpt('template_username');
    my $guest_password = $cfg_XML->getOpt('template_password');

#	my ($guest_username, $guest_password) = ('root', '111111');
    my $vmx_path = $self->get_vmx_path($vm_name);
    my $cmd = "vmrun -T vc -h '$url' -u '$username' -p '$password' -gu '$guest_username' -gp '$guest_password' $operation_type '$vmx_path' $rest_args";
    #print 'Debug: vmrun command:  ' . $cmd . "\n";
    my $output=`$cmd`;
    print ".";
    #print $output;
}


sub vmrun_new {
    my ($self, %args) = @_;
    my ($vm_name, $operation_type, $rest_args) = @args{'vm_name', 'operation_type', 'rest_args'};
    my ($url, $username, $password) = ($self->{'url'}, $self->{'username'}, $self->{'password'});

    $url =~ /(.*)\/vimService/;
    $url = $1;
    my $cfg_XML = Config_XML->new('./config.xml');

    # different here with "vmrun"
    my $guest_username = $cfg_XML->getOpt('template_dd_username');
    my $guest_password = $cfg_XML->getOpt('template_dd_password');

    my $vmx_path = $self->get_vmx_path($vm_name);
    my $cmd = "vmrun -T vc -h '$url' -u '$username' -p '$password' -gu '$guest_username' -gp '$guest_password' $operation_type '$vmx_path' $rest_args";
    #print 'Debug: vmrun command:  ' . $cmd . "\n";
    my $output=`$cmd`;
    print ".";
    #print $output;
}

sub vix_put_file_new {
    my ($self, $vm_name, $host_file, $guest_file) = @_;
    $self->vmrun_new(vm_name => $vm_name, operation_type => 'copyFileFromHostToGuest', rest_args => "'$host_file' '$guest_file'");
}

sub vix_put_file {
    my ($self, $vm_name, $host_file, $guest_file) = @_;
    $self->vmrun(vm_name => $vm_name, operation_type => 'copyFileFromHostToGuest', rest_args => "'$host_file' '$guest_file'");
}

sub vix_delete_file {
    my ($self, $vm_name, $guest_file) = @_;
    $self->vmrun(vm_name => $vm_name, operation_type => 'deleteFileInGuest', rest_args => "'$guest_file'");
}

sub vix_get_file {
    my ($self, $vm_name, $guest_file, $host_file) = @_;
    $self->vmrun(vm_name => $vm_name, operation_type => 'copyFileFromGuestToHost', rest_args => "'$guest_file' '$host_file'");
}

sub vix_popen {
    my ($self, $vm_name, $cmd) = @_;
    $self->vmrun(vm_name => $vm_name, operation_type => 'runScriptInGuest', rest_args => "/bin/bash '$cmd > /tmp/output'");
    if ($? != 0) {
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
    $self->vix_get_file($vm_name, '/tmp/output', '/tmp/output');
    open(DAT, '/tmp/output');
    my $output;
    read DAT, $output, 1024;
    close(DAT);
    return $output;
}

sub configure_ip {
    my ($self, $vm_name) = @_;
    if ($Common_Utility::vm_ip_map{$vm_name}){
    	return $Common_Utility::vm_ip_map{$vm_name};
    }
    my $output = $self->vix_popen($vm_name, 'ifconfig eth0|tee');
    $output =~ /inet addr:([.0-9]+)/;
    my $ip = $1;
    if (!$ip){
        die "Error: when configuring ip: Maybe eth0 does not starup.";
    }
    $Common_Utility::vm_ip_map{$vm_name} = $ip;
    return $ip;
}

sub get_vm {
    my ($self, $vm_name) = @_;
    my $vm_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                          filter => {'name' => $vm_name});
    return $vm_view;
}

sub get_vmx_path {
    my ($self, $vm_name) = @_;
	return $self->get_vm($vm_name)->config->files->vmPathName;
}

sub clone {
    my ($self, %args) = @_;

    my ($vm_name_source, $vm_name_destination) = @args{"vm_name_source", "vm_name_destination"};

    my $vm_source_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                        filter => {'name' => "$vm_name_source"});
    if (!$vm_source_view) {
        die "Source virtual machine '$vm_name_source' not found\n";
    }
    
    my $host_dest_view = $self->select_host();
    #print "host:" . $host_dest_view->name ."...";
    my $comp_res_view = Vim::get_view(mo_ref => $host_dest_view->parent);

    # Get datastore info for the destination host
    my $ds_name = $args{'datastore'};
    #my %ds_info = $self->get_datastore(host_view => $host_dest_view, datastore => 'Storage171_2');
    my %ds_info = $self->get_datastore(host_view => $host_dest_view);
#    my %ds_info = $self->get_datastore(host_view => $host_dest_view,
#                                datastore => $ds_name);

    # Create RelocateSpec using the destination host's resource pool;
    # datastore was either specified by the user or was picked from the
    # available datastores on the host
    # XXX Allow setting things like 'transform' and 'disk'  
    my $relocate_spec = VirtualMachineRelocateSpec->new(
        datastore => $ds_info{mor},
        host => $host_dest_view,
        pool => $comp_res_view->resourcePool);

    # Create CloneSpec corresponding to the RelocateSpec
    # XXX Don't hardcode things here, like 'powerOn', 'template', etc.
    my $clone_spec = VirtualMachineCloneSpec->new(
        powerOn => 0,
        template => 0,
        location => $relocate_spec);

    # Clone source vm, pass vm host, folder and new vm name
    $vm_source_view->CloneVM(folder => $vm_source_view->parent,
                      name => $vm_name_destination,
                      spec => $clone_spec);
}

sub linkedclone {
    my ($self, %args) = @_;
    #my ($vm_name_source, $vm_name_dest, $host_dest_view) = @args{"vm_name_source", "vm_name_destination", "host_dest_view"}; 
    my ($vm_name_source, $vm_name_dest) = @args{"vm_name_source", "vm_name_destination"}; 
    #print ("vm_name_source: ".$vm_name_source."\n");
    #print ("vm_name_dest: ".$vm_name_dest."\n");


    my $vm_source_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                        filter => {'name' => "$vm_name_source"});

    #########################################
    #create VM snapshots here.

    #print "create VM snapshots here.\n";
    my $sname = "template-snapshot";

    if (!defined $vm_source_view->snapshot) {
    	$vm_source_view->CreateSnapshot(name => $sname,
                                        description => 'Snapshot created for virtual machine: '. $vm_name_source,
                                        memory => 0,
                                        quiesce => 0);
	$vm_source_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                        filter => {'name' => "$vm_name_source"});
    }

    #Select host randomly.
    
    #print "Select host randomly.\n";
    my $host_views = Vim::find_entity_views(view_type => 'HostSystem');
    #my $index  = rand(@$host_views);
    #print "Index is: ".$index."\n";
    #my $host_dest_view =  $host_views->[$index];
    #print "Selected host is: ".$host_dest_view->name."\n";
    

    my $host_dest_view = undef;
    foreach (@$host_views){
	my $temp_host_view = $_;
    	my $host_vm_views = Vim::get_views(mo_ref_array=>$temp_host_view->vm);
    #	my $vms = get_entities(view_type => 'VirtualMachine', obj => $_);
    	foreach (@$host_vm_views) {
    	    my $vmname = $_->name;
    	    if ($vmname eq $vm_name_source) {
    	    	$host_dest_view = $temp_host_view;
    	    }
    	}
    }

    #Get resource Pool.
    #print "Get Resource Pool\n";
    my $comp_res_view = Vim::get_view(mo_ref => $host_dest_view->parent);
    my $datastore_mor_array=$host_dest_view->datastore;
    my $datastores = Vim::get_views(mo_ref_array => $datastore_mor_array);

    my $datastore_mof = undef;

    my $ds_num = scalar(@$datastores);
    # get first available datastore
    #print "get first available datastore\n";
    my $ram_index = int(rand($ds_num));
    print ("Picking up datastore num: ".$ram_index."\n");
    foreach (@$datastores){
        #print "datastore: ".($_->summary->name)." accessible: ".$_->summary->accessible."\n";
        #my $ram_index = int(rand($ds_num));
        if ($_->summary->accessible && $ram_index >= 0) {
            # print $_->summary->name;    
	    $datastore_mof = $_->{mo_ref};
            $ram_index--;
        }
    }  

    my $relocate_spec = VirtualMachineRelocateSpec->new(
        datastore => $datastore_mof,
        host => $host_dest_view,
        pool => $comp_res_view->resourcePool,
        diskMoveType => "createNewChildDiskBacking");
    
    my $vm_config_spec = VirtualMachineConfigSpec->new(
                                                  name => $vm_name_dest,
                                                  memoryMB => "2048",
                                                  numCPUs => "2");
    

    #this is a linked clone!!!
    my $clone_spec = VirtualMachineCloneSpec->new(
        powerOn => 0,
        template => 0,
        location => $relocate_spec,
        snapshot => $vm_source_view->snapshot->currentSnapshot,
        config   => $vm_config_spec);

    $vm_source_view->CloneVM(folder => $vm_source_view->parent,
                      name => $vm_name_dest,
                      spec => $clone_spec);
}


sub get_config_spec() {

   my $parser = XML::LibXML->new();
   my $tree = $parser->parse_file(Opts::get_option('filename'));
   my $root = $tree->getDocumentElement;
   my @cspec = $root->findnodes('Virtual-Machine-Spec');
   my $vmname ;
   my $vmhost  ;
   my $guestid;
   my $datastore;
   my $disksize;  # in KB;
   my $memory = 1024;  # in MB;
   my $num_cpus = 1;
   my $nic_network;
   my $nic_poweron = 1;

   foreach (@cspec) {

      if ($_->findvalue('Guest-Id')) {
         $guestid = $_->findvalue('Guest-Id');
      }
      if ($_->findvalue('Memory')) {
         $memory = $_->findvalue('Memory');
      }
      if ($_->findvalue('Number-of-CPUS')) {
         $num_cpus = $_->findvalue('Number-of-CPUS');
      }
      $vmname = Opts::get_option('vmname_destination');
   }

   my $vm_config_spec = VirtualMachineConfigSpec->new(
                                                  name => $vmname,
                                                  memoryMB => $memory,
                                                  numCPUs => $num_cpus,
                                                  guestId => $guestid );
   return $vm_config_spec;
}




sub get_entities {
   my %args = @_;
   my $view_type = $args{view_type};
   my $obj = $args{obj};

   my $sc = Vim::get_service_content();
   my $service = Vim::get_vim_service();

   my $property_spec = PropertySpec->new(all => 0,
                                         type => $view_type->get_backing_type());
   my $property_filter_spec = $view_type->get_search_filter_spec($obj,[$property_spec]);
   my $obj_contents = $service->RetrieveProperties(_this => $sc->propertyCollector,
                                                   specSet => $property_filter_spec);
   my $result = Util::check_fault($obj_contents);
   return $result;
}

sub get_datastore {   
   my ($self, %args) = @_;
   my $host_view = $args{host_view};
   my $config_datastore = $args{datastore};
   my $name = undef;
   my $mor = undef;   
   
   my $ds_mor_array = $host_view->datastore;
   my $datastores = Vim::get_views(mo_ref_array => $ds_mor_array);

   my $found_datastore = 0;

   # User specified datatstore name.  It's possible no such
   # datastore exists, in which case an error is generated.
   if(defined($config_datastore)) {
      foreach (@$datastores) {
         $name = $_->summary->name;                  
         if($name eq $config_datastore) { # if datastore available to host
            $found_datastore = 1;
            $mor = $_->{mo_ref};
            last;
         }
      }
   }
   # No datatstore name specified.  The only only way to not find a
   # datastore in this case is if the host doesn't have any attached.
   else {
      my $disksize = 0;
      foreach (@$datastores) {
         my $ds_disksize = ($_->summary->freeSpace);
         
         if($ds_disksize > $disksize && $_->summary->accessible) {
            $found_datastore = 1;
            $name = $_->summary->name;
            $mor = $_->{mo_ref};
            $disksize = $ds_disksize;
         }
      }
   }

   if (!$found_datastore) {
      my $host_name = $host_view->name;
      my $ds_name = "<any accessible datastore>";
      if (Opts::option_is_set('datastore')) {
         $ds_name = Opts::get_option('datastore');
      }
      die "Datastore '$ds_name' is not available to host $host_name\n";
   }

   return (name => $name, mor => $mor);
}

sub select_host_smart {
    my ($self, %args) = @_;
    my $host_views = Vim::find_entity_views(view_type => 'HostSystem');
#Choose a host in following codes...
#Here just consider free disk space

    my $max_free_space = 0;
    my $max_free_space_host;
    foreach(@$host_views) {
        my $free_space = 0;
        my $datastores = Vim::get_views(mo_ref_array => $_->datastore);
        foreach my $ds (@$datastores) {
            $free_space += $ds->summary->freeSpace;
        }
        if($free_space>$max_free_space){
            $max_free_space = $free_space;
            $max_free_space_host = $_;
        }
    }
    return $max_free_space_host;
}

sub get_host_num {
    my ($self, %args) = @_;
    my $host_views = Vim::find_entity_views(view_type => 'HostSystem');
    my $num = 0;
    foreach(@$host_views) {
       $num=$num+1;
    }
    #print("Host number is:".$num."\n");
    return $num;
}

sub select_host {
    my ($self, %args) = @_;
    return select_host_random();
    # return select_host_smart();
}

sub select_host_random {
    my ($self, %args) = @_;
    my $host_views = Vim::find_entity_views(view_type => 'HostSystem');
    my $index  = rand(@$host_views);
    return $host_views->[$index];
}
1;
##################################################################################

package VM;

sub get_ip_by_name{
	my %args = @_;
	my $name = $args{"name"};
	my $vc_url = $args{"vc_url"};
	my $hostuser = $args{"hostuser"};
	my $hostpasswd = $args{"hostpasswd"};
	my $guest_user = $args{"guest_user"};
	my $guest_passwd = $args{"guest_passwd"};
	my @output;
#	print("\nGetting IP of VM $name ... ");
		my $vmxPath = VC::get_vmx_path($name);
#print $guest_user." ".$guest_passwd."\n";
		my $cmd = "vmrun -T vc -h ".$vc_url." -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' runScriptInGuest "."\"$vmxPath\" "."/bin/bash "."\"ifconfig>root/ip_output;\"";

		print $cmd."\n";
		@output=`$cmd`;
		print @output;
		print ("... ");		

		$cmd = "vmrun -T vc -h ".$vc_url." -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromGuestToHost "."\"$vmxPath\" ".'/root/ip_output '.'./ip_output';

#		print $cmd."\n";
		@output = `$cmd`;
		print @output;
		print ("... ");
		$cmd = "vmrun -T vc -h ".$vc_url." -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' runScriptInGuest "."\"$vmxPath\" "."/bin/bash ".'"rm root/ip_output;"';
#		print $cmd."\n";
		@output = `$cmd`;
		print @output;
		print ("... ");
	my $ip;	
		if(open(IPFILE,"./ip_output")) 
		{
			my $line;
			do {
				$line = <IPFILE>;
			}until($line =~ /eth\d/);
			$line = <IPFILE>;
			$line =~ /inet addr\:(\d+)\.(\d+)\.(\d+)\.(\d+)/;
			$ip = $1.".".$2.".".$3.".".$4;
			print "$ip\n";
			close(IPFILE);
			unlink "./ip_output";
		}	
		else
		{
			die("\ncannot open ip_output file!\n");
		}
		return $ip;
}
1;

##################################################################################

package Cluster;

sub gen_vm_name {
    my %args = @_;
    my ($base, $suffix) = @args{'base', 'suffix'};
    return $base . '_' . $suffix;
}

sub gen_vm_names {
    my %args = @_;
    my @vm_names;
    my $num_vms = $args{'num_vms'};

    if ($num_vms == 1) {
        push(@vm_names, $args{'base'}.'');
    } else {
    	for($_ = 0; $_ < $num_vms; $_++){
            my $vm_name = gen_vm_name(base => $args{'base'}, suffix => $_);
            push(@vm_names, $vm_name);
    	}
    }
    
    return \@vm_names;
}

sub gen_vm_names_new {
    my %args = @_;
    my @vm_names;

    for($_ = 0; $_ < $args{'num_vms'}; $_++){
        my $vm_name = gen_vm_name(base => $args{'base'}, suffix => $_);
        push(@vm_names, $vm_name);
    }

    return \@vm_names;
}


sub new {
    my ($class, %args) = @_;
    my $self = \%args;
    
    bless $self, $class;
    # !!!Just remove it.
    my $vm_names = $self->list();
    $self->{'num_vms'} = @$vm_names;
    return $self;
}

sub repr {
    my $self = shift;
    my $attr = Common_Utility::map_format($self);
    my $vm_list = Common_Utility::list_format($self->list_details());
    return $attr . "VM names\t Network IP\t   Role\n" . $vm_list
}

sub list_details {
    my ($self, %args) = @_;
    my $vc = $self->{'vc'};
    my $vm_list = $self->list();
    my @vm_details;
	my $role;
    foreach my $vm_name (@$vm_list) {
		if ($vm_name =~ /\.0\b/){
			$role='Master-Namenode';
		}elsif($vm_name =~ /\.1\b/){
			#$role='Master-JobTracker';
			#0.23 only
			$role='Master-ResourceManager';
		}else{
			$role='Slave';
		}
			
        push (@vm_details, $vm_name . "\t" . $vc->configure_ip($vm_name)."\t".$role);
    }
    return \@vm_details;
}

sub getNameNodeIP{
	my($self, %args) = @_;
	my $vc = $self->{'vc'};
	my $vm_list = $self->list();
	my ($namenode_name) = @$vm_list;
	my $ip = $vc->configure_ip($namenode_name);
	return $ip;
}

sub list {
    my ($self, %args) = @_;
    
    my $name_template = $args{'node_name'};

    my @vm_names;

    if ($name_template) {
    	my $vm_views = Vim::find_entity_views(view_type => 'VirtualMachine',
                                         filter => { 'name' => qr/$name_template/ });
    	foreach my $vm_view (@$vm_views) {
            push (@vm_names,  $vm_view->name);
    	}
    } else {
        # Get all nodes in cluster into the list.
        my $cfg_XML = Config_XML->new('./config.xml');

        my @cluster_names;
        # Resource Manager
        my $rm_name = $cfg_XML->getOpt('name_rm');
        push (@cluster_names, $rm_name);
        
	# Name Node
        my $nn_name = $cfg_XML->getOpt('name_nn');
        push (@cluster_names, $nn_name);
        
	# Data Node
        my $dn_name = $cfg_XML->getOpt('name_dn');
        push (@cluster_names, $dn_name);
        
	# Node Manager
        my $nm_name = $cfg_XML->getOpt('name_nm');
        push (@cluster_names, $nm_name);
        
	# Compute Node
        my $cn_name = $cfg_XML->getOpt('name_cn');
        push (@cluster_names, $cn_name);
   
        foreach my $name_format (@cluster_names) {
    	    my $vm_views = Vim::find_entity_views(view_type => 'VirtualMachine',
                                         filter => { 'name' => qr/$name_format/ });
    	    foreach my $vm_view (@$vm_views) {
            	push (@vm_names,  $vm_view->name);
    	    }
        }
    }

    @vm_names = sort(@vm_names);
    return \@vm_names;
}

sub batch_vms_operation {
    my ($self, %args) = @_;
    my ($vm_names, $operation, $msg) = @args{'vm_names', 'operation', 'msg'};
    my $vc = $self->{'vc'};
    my @vms = map {$vc->get_vm($_)} @$vm_names;
    print "#Batch operation start...\n";
    foreach my $vm (@vms) {
        print $vm->name . ":" . $msg . "...";
        eval
        {
            $operation->($vm);
        };
        if ($@) {
	    print "already power on.\n"
	} else {	
            print "done.\n"
	}
    }
    print "#Batch operation end.\n"
}

sub all_vms_operation {
    my ($self, %args) = @_;
    my ($operation, $msg) = @args{'operation', 'msg'};
    my $vm_names = $self->list();
    $self->batch_vms_operation(vm_names => $vm_names, operation => $operation, msg => $msg);
}

sub shutdown {
    my ($self, %args) = @_;
    $self->all_vms_operation(operation => sub {$_[0]->ShutdownGuest();}, msg => 'shutdown');
}

sub poweron {
    my ($self, %args) = @_;
    $self->all_vms_operation(operation => sub {$_[0]->PowerOnVM();}, msg => 'poweron');
}

sub reset {
    my ($self, %args) = @_;
    #$self->all_vms_operation(operation => sub {$_[0]->ResetVM();}, msg => 'reset');
    $self->reset_nodemanagers();
    $self->reset_resourcemanagers();
    $self->reset_namenodes();
    $self->reset_datanodes();
}

sub reset_nodemanagers {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');
    my $nm_name = $cfg_XML->getOpt('name_nm');    
    my $nm_list = $self->list(node_name => $nm_name);

    $self->vms_operation(vm_names => $nm_list, operation => sub {$_[0]->ResetVM();}, msg => 'reset');
}

sub reset_resourcemanagers {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');
    my $rm_name = $cfg_XML->getOpt('name_rm');    
    my $rm_list = $self->list(node_name => $rm_name);

    $self->vms_operation(vm_names => $rm_list, operation => sub {$_[0]->ResetVM();}, msg => 'reset');
}

sub reset_computenodes {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');
    my $cn_name = $cfg_XML->getOpt('name_cn');    
    my $cn_list = $self->list(node_name => $cn_name);

    $self->vms_operation_delay(vm_names => $cn_list, operation => sub {$_[0]->ResetVM();}, msg => 'reset');
}

sub reset_namenodes {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');
    my $nn_name = $cfg_XML->getOpt('name_nn');    
    my $nn_list = $self->list(node_name => $nn_name);

    $self->vms_operation(vm_names => $nn_list, operation => sub {$_[0]->ResetVM();}, msg => 'reset');
}

sub reset_datanodes {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');
    my $dn_name = $cfg_XML->getOpt('name_dn');    
    my $dn_list = $self->list(node_name => $dn_name);

    $self->vms_operation(vm_names => $dn_list, operation => sub {$_[0]->ResetVM();}, msg => 'reset');

}


sub nodemanager_operation {
    my ($self, %args) = @_;
    my ($operation, $msg) = @args{'operation', 'msg'};
    my $vm_names = $self->list();
    $self->batch_vms_operation(vm_names => $vm_names, operation => $operation, msg => $msg);
}

sub vms_operation {
    my ($self, %args) = @_;
    my ($vm_names, $operation, $msg) = @args{'vm_names', 'operation', 'msg'};
    my $vc = $self->{'vc'};
    my @vms = map {$vc->get_vm($_)} @$vm_names;
    foreach my $vm (@vms) {
        print $vm->name . ":" . $msg . "...";
        eval
        {
            $operation->($vm);
        };
        if ($@) {
	    print "already power on.\n"
	} else {	
            print "done.\n"
	}
    }
}

sub vms_operation_delay {
    my ($self, %args) = @_;
    my ($vm_names, $operation, $msg) = @args{'vm_names', 'operation', 'msg'};
    my $vc = $self->{'vc'};
    my @vms = map {$vc->get_vm($_)} @$vm_names;
    foreach my $vm (@vms) {
        print $vm->name . ":" . $msg . "...";
        sleep(5);
        eval
        {
            $operation->($vm);
        };
        if ($@) {
	    print "already power on.\n"
	} else {	
            print "done.\n"
	}
    }
}

sub single_vm_operation {
    my ($self, %args) = @_;
    print ("Debug: single_vm_operation. \n");
    my ($vm_name, $operation, $msg) = @args{'vm_name', 'operation', 'msg'};
    my $vc = $self->{'vc'};
    print ("Debug: Before get vm name: ".$vm_name."\n");
    my $vm = $vc->get_vm($vm_name);
    print ("Debug: After get vm name: ".$vm_name."\n");
    print $vm->name . ":" . $msg . "...";
    eval
    {
        $operation->($vm);
    };
    if ($@) {
	print "already power on.\n"
    } else {	
        print "done.\n"
    }
}

sub poweroff {
    my ($self, %args) = @_;
    $self->all_vms_operation(operation => sub {$_[0]->PowerOffVM();}, msg => 'poweroff');
}

sub vm_new {
    my ($self, $vm_name) = @_;
    my $vc = $self->{'vc'};
    print $vm_name . ':' . 'create...';
    # use linked clone here.
    $vc->linkedclone(vm_name_source => $self->{'vm_template'}, vm_name_destination => $vm_name);
    print "done.\n"
}


sub vm_del {
    my ($self, $vm_name) = @_;
    my $vc = $self->{'vc'};
    print $vm_name . ':' . 'delete...';
    $vc->get_vm($vm_name)->Destroy();
    print "done.\n"
}

sub resize {
    my ($self, %args) = @_;
    my $vc = $self->{'vc'};
    my $request_num_vms = $args{'num_vms'};
    $self->{'num_vms'} = $request_num_vms;
    my $vm_names = $self->list();
    
    my $request_vm_names = gen_vm_names(base => $self->{'name_template'}, num_vms => $self->{'num_vms'});

    my $new_vms = Common_Utility::list_sub($request_vm_names, $vm_names);
    map {$self->vm_new($_)} @$new_vms;

    my $del_vms = Common_Utility::list_sub($vm_names, $request_vm_names);
    map {$self->vm_del($_)} @$del_vms;
}

sub fast_provision {

    my ($self, %args) = @_;
    my $vc = $self->{'vc'};
    my $request_num_vms = $args{'num_vms'};
    $self->{'num_vms'} = $request_num_vms;

    my $cfg_XML = Config_XML->new('./config.xml');

    # Yarn node template
    my $yarn_template = $cfg_XML->getOpt('template_dd_url');
    # NodeManager template
    my $nm_template = $cfg_XML->getOpt('template_nm_url');
    # Compute Node template
    my $cn_template = $cfg_XML->getOpt('template_cn_url');

    # Resource Manager
    my $rm_name = $cfg_XML->getOpt('name_rm');
    # Name Node
    my $nn_name = $cfg_XML->getOpt('name_nn');
    # Data Node
    my $dn_name = $cfg_XML->getOpt('name_dn');
    # Node Manager
    my $nm_name = $cfg_XML->getOpt('name_nm');
    # Compute Node
    my $cn_name = $cfg_XML->getOpt('name_cn');
   
    # Get host number 
    #my $host_num = $vc->get_host_num();
    my $host_num = $self->get_deployed_host_num();

    # Provison the whole cluster
    if ($request_num_vms>=0) {
        # Provision Resource Manager
    	$self->fast_provision_each_role(num_vms => '1', template_name =>$yarn_template, node_name => $rm_name);

    	# Provision Name Node
    	$self->fast_provision_each_role(num_vms => '1', template_name =>$yarn_template, node_name => $nn_name);

    	# Provision Data Nodes
    	$self->fast_provision_each_role(num_vms => $host_num, template_name =>$yarn_template, node_name => $dn_name);

    	# Provision Node Managers
    	$self->fast_provision_each_role(num_vms => $host_num, template_name =>$nm_template, node_name => $nm_name);

    	# Provision Compute Nodes
    	$self->fast_provision_each_role(num_vms => $request_num_vms, template_name =>$cn_template, node_name => $cn_name);
    }
    elsif ($request_num_vms==-1){

        # Delete Resource Manager
    	$self->fast_provision_each_role(num_vms => '0', template_name =>$yarn_template, node_name => $rm_name);

    	# Delete Name Node
    	$self->fast_provision_each_role(num_vms => '0', template_name =>$yarn_template, node_name => $nn_name);

    	# Delete Data Nodes
    	$self->fast_provision_each_role(num_vms => '0', template_name =>$yarn_template, node_name => $dn_name);

    	# Delete Node Managers
    	$self->fast_provision_each_role(num_vms => '0', template_name =>$nm_template, node_name => $nm_name);

    	# Delete Compute Nodes
    	$self->fast_provision_each_role(num_vms => '0', template_name =>$cn_template, node_name => $cn_name);

    }

}

sub fast_provision_each_role {
    my ($self, %args) = @_;
    my $vc = $self->{'vc'};

    # Num of compute nodes.
    my $request_num_vms = $args{'num_vms'};
    my $request_template = $args{'template_name'};
    my $request_name = $args{'node_name'};

    #$self->{'num_vms'} = $request_num_vms;
    my $vm_names = $self->list(node_name => $request_name);
    
    #Only one template on each host
    my @template_names = $self->list_template(template_name => $request_template);

    my $request_vm_names = gen_vm_names(base => $request_name, num_vms => $request_num_vms);

    my $new_vms = Common_Utility::list_sub($request_vm_names, $vm_names);
    
    # Get number of templates.
    my $template_length = @template_names;
    
    if ($template_length == 0) {
        print("error: no template is found with name: ".$request_template."\n");
    }
    my $index = 0 % $template_length;
    
    foreach (@$new_vms) {
    	$index = ($index + 1) % $template_length;
    	$self->vm_fast_new(vm_name =>$_, template_name => $template_names[$index]);
    }
    
    my $del_vms = Common_Utility::list_sub($vm_names, $request_vm_names);
    map {$self->vm_del($_)} @$del_vms;
}

# We have assumption that nm templates number equals to deployed host number, which means u only put templates on hosts you want to deploy
sub get_deployed_host_num {
    my ($self, %args) = @_;

    my $cfg_XML = Config_XML->new('./config.xml');

    # NodeManager template
    my $nm_template = $cfg_XML->getOpt('template_nm_url');

    my $nm_templates_num = scalar($self->list_template(template_name => $nm_template));
    return $nm_templates_num;
}

sub list_template {
    my ($self, %args) = @_;
    my $template_name = $args{'template_name'};
    # my $template_name = $self->{'vm_template'};
    my $vm_views = Vim::find_entity_views(view_type => 'VirtualMachine',
                                         filter => { 'name' => qr/$template_name/ });
    my @template_names;
    foreach my $vm_view (@$vm_views) {
        push (@template_names,  $vm_view->name);
        #print ("List: template name: ".$vm_view->name."\n");
    }
    @template_names = sort(@template_names);
    return @template_names;
}

sub vm_fast_new {
    my ($self, %args) = @_;
    my $vm_name = $args {'vm_name'};
    my $template_name = $args {'template_name'};
    my $vc = $self->{'vc'};
    print $vm_name . ':' . 'create...';


    $vc->linkedclone(vm_name_source => $template_name, vm_name_destination => $vm_name);
    print "done.\n"
}

sub test {
    my ($self, %args) = @_;
	print $self->getNameNodeIP();
	print"\n";
}
sub getVmxPathByVmName(){
	my ($self, $vmname) = @_;
	my $vm_view = Vim::find_entity_view(view_type => 'VirtualMachine',
                                        filter => {'name' => $vmname});
    if (!$vm_view) {
        die "Source virtual machine '$vmname' not found\n";
    }
	
	my $vmxPath = $vm_view->config->files->vmPathName;
	return $vmxPath;	
}

sub gen_ip_host_map {
    my($self, $file, %ip_host_mapping) = @_;
    if(open(HOST_MAPPING,">".$file)) {

        foreach my $ip (keys(%ip_host_mapping)) {
            print (HOST_MAPPING $ip_host_mapping{$ip}."    ".$ip."\n");
        }

        close HOST_MAPPING;
    } else {
        die ("\n cannot generate host-ip mapping.\n");
    }

}

sub write_to_file {
    my($self, $file, $str) = @_;
    if(open(FILE_PATH,">".$file)) {
            print (FILE_PATH $str);
        close FILE_PATH;
    } else {
        die ("\n cannot write ".$str." to file: ".$file."\n");
    }
}

sub gen_network_interfaces {
    my($self,$file,$ip) = @_;
    #print $ip."\n";
    if(open(NET_INT,">".$file)) {
	print(NET_INT "auto lo"."\n".
	    'iface lo inet loopback'."\n\n".
	    'auto eth0'."\n".
	    'iface eth0 inet dhcp'."\n\n".
	    'auto eth1'."\n".
	    'iface eth1 inet static'."\n".
	    'address '.$ip."\n".
	    'netmask 255.255.255.0'."\n".
	    'network 192.168.1.0'."\n".
	    'broadcast 192.168.1.255'."\n".
	    'gateway 192.168.1.254'."\n");
        close NET_INT;
    }
	else {
	    die("\ncannot generate network interfaces\n");
	}
}


sub gen_network_interfaces_new {
    my($self,$file,$ip) = @_;
    #print $ip."\n";
    if(open(NET_INT,">".$file)) {
	print(NET_INT "auto lo"."\n".
	    'iface lo inet loopback'."\n\n".
	    'auto eth0'."\n".
	    'iface eth0 inet static'."\n".
	    'address '.$ip."\n".
	    'netmask 255.255.255.0'."\n".
	    'network 192.168.1.0'."\n".
	    'broadcast 192.168.1.255'."\n".
	    'gateway 192.168.1.254'."\n");
        close NET_INT;
    }
	else {
	    die("\ncannot generate network interfaces\n");
	}
}

sub gen_fstab {
    my($self,$file,$ip) = @_;
    if(open(FSTAB,">".$file)){
	print(FSTAB ''."\n".
        'proc            /proc           proc    nodev,noexec,nosuid 0       0'."\n".
        '# / was on /dev/sda1 during installation'."\n".
        'UUID=aee3605e-a560-43ec-a639-1f7cbe733455 /               ext4    errors=remount-ro 0       1'."\n".
        '# swap was on /dev/sda5 during installation'."\n".
        'UUID=db6406a2-d9d0-4751-abdf-ff1af23f6bd7 none            swap    sw              0       0'."\n".
        '/dev/fd0        /media/floppy0  auto    rw,user,noauto,exec,utf8 0       0'."\n".
        $ip.':/tmp/nm-local-dir  /tmp/nm-local-dir       nfs4    _netdev,auto    0       0'."\n".
        $ip.':/tmp/logs  /tmp/logs       nfs4    _netdev,auto    0       0'."\n".
        $ip.':/usr/local/hadoop  /usr/local/hadoop       nfs4    _netdev,auto    0       0'."\n");
        close FSTAB;
    } else {
        die ("\ncannot generate fs tab\n");
    }
}


sub gen_xml_site {
	my($self,$file,$ip) = @_;
	if(open(CORE_XML,">".$file))
    {
	print(CORE_XML '<?xml version="1.0"?>'."\n".
	               '<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>'."\n\n".
	               '<!-- Put site-specific property overrides in this file. -->'."\n".
	               '<configuration>'."\n".
	               '    <property>'."\n".
	               '        <name>fs.default.name</name>'."\n".
	               '        <value>hdfs://'.$ip.':9000</value>'."\n".
	               '        <final>true</final>'."\n".
	               '    </property>'."\n".
	               '</configuration>'."\n");
	close CORE_XML;
	}
	else{
	    die("\ncannot generate core-site.xml\n");
	}
}


sub gen_yarn_site {
	my($self,$file,$rm_hostname, $nm_hostname) = @_;
	if(open(YARN_XML,">".$file))
    {
	print(YARN_XML 
'<?xml version="1.0"?>
<configuration>

<!-- Site specific YARN configuration properties -->
  <property>
    <name>yarn.resourcemanager.resource-tracker.address</name>

    <description>host is the hostname of the resource manager and
    port is the port on which the NodeManagers contact the Resource Manager.
    </description>
  </property>

  <property>
    <name>yarn.resourcemanager.scheduler.address</name>
    <value>'.$rm_hostname.':54313</value>
    <description>host is the hostname of the resourcemanager and port is the port
    on which the Applications in the cluster talk to the Resource Manager.
    </description>
  </property>

  <property>
    <name>yarn.resourcemanager.scheduler.class</name>
    <value>org.apache.hadoop.yarn.server.resourcemanager.scheduler.capacity.CapacityScheduler</value>
    <description>In case you do not want to use the default scheduler</description>
  </property>

  <property>
    <name>yarn.resourcemanager.address</name>
    <value>'.$rm_hostname.':54311</value>
    <description>the host is the hostname of the ResourceManager and the port is the port on
    which the clients can talk to the Resource Manager. </description>
  </property>

  <property>
    <name>yarn.nodemanager.local-dirs</name>
    <value></value>
    <description>the local directories used by the nodemanager</description>
  </property>

  <property>
    <name>yarn.nodemanager.address</name>
    <value>'.$nm_hostname.':54312</value>
    <description>the nodemanagers bind to this port</description>
  </property>

  <property>
    <name>yarn.nodemanager.resource.memory-mb</name>
    <value>10240</value>
    <description>the amount of memory on the NodeManager in GB</description>
  </property>
 <property>
    <name>yarn.nodemanager.remote-app-log-dir</name>
    <value>/app-logs</value>
    <description>directory on hdfs where the application logs are moved to </description>
  </property>

   <property>
    <name>yarn.nodemanager.log-dirs</name>
    <value></value>
    <description>the directories used by Nodemanagers as log directories</description>
  </property>

  <property>
    <name>yarn.nodemanager.aux-services</name>
    <value>mapreduce.shuffle</value>
    <description>shuffle service that needs to be set for Map Reduce to run </description>
  </property>

  <property>
    <name>yarn.nodemanager.aux-services.mapreduce.shuffle.class</name>
    <value>org.apache.hadoop.mapred.ShuffleHandler</value>
  </property>

  <property>
    <name>yarn.resourcemanager.resource-tracker.address</name>
    <value>'.$rm_hostname.':8025</value>
  </property>


</configuration>');
        close YARN_XML;
	}
	else{
	    die("\ncannot generate yarn-site.xml\n");
	}
}

sub gen_core_site {
	my($self,$file,$nn_hostname) = @_;
	if(open(CORE_XML,">".$file))
    {
	print(CORE_XML 
'<?xml version="1.0"?>
<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>

<configuration>
  <property>
    <name>fs.default.name</name>
    <value>hdfs://'.$nn_hostname.':54310</value>
    <description>The name of the default file system.  Either the
      literal string "local" or a host:port for NDFS.
    </description>
    <final>true</final>
  </property>

  <property>
    <name>fs.trash.interval</name>
    <value>360</value>
    <description>Number of minutes between trash checkpoints.
      If zero, the trash feature is disabled.
    </description>
  </property>

  <property>
    <name>hadoop.security.authentication</name>
    <value>simple</value>
    <description>
      Set the authentication for the cluster. Valid values are: simple or
      kerberos.
    </description>
  </property>

  <property>
    <name>hadoop.security.authorization</name>
    <value>false</value>
    <description>
      Enable authorization for different protocols.
    </description>
  </property>

  <property>
    <name>hadoop.security.groups.cache.secs</name>
    <value>14400</value>
  </property>

  <property>
    <name>hadoop.http.filter.initializers</name>
    <value>org.apache.hadoop.http.lib.StaticUserWebFilter</value>
  </property>

</configuration>');
	close CORE_XML;
	}
	else{
	    die("\ncannot generate core-site.xml\n");
	}
}

















sub gen_xml_mapred{
	my($self,$file,$ip)=@_;
	if(open(MAPRED_XML,">".$file))
	{
		print(MAPRED_XML '<?xml version="1.0"?>'."\n".
						'<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>'."\n\n".
						'<!-- Put site-specific property overrides in this file. -->'."\n".
						'<configuration>'."\n".
						'    <property>'."\n".
						'        <name>mapred.job.tracker</name>'."\n".
						'        <value>'.$ip.':9001</value>'."\n".
						'        <final>true</final>'."\n".
						'    </property>'."\n".
						'</configuration>'."\n"
			);
		close MAPRED_XML;
	}
	else{
		die("\ncannot generate mapred-site.xml\n");
	}
}



#0.23 only
sub gen_xml_yarn{
	my($self,$file,$nm_ip,$rm_ip)=@_;
	if(open(YARN_XML,">".$file))
	{
		print(YARN_XML '<?xml version="1.0"?>'."\n".
						'<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>'."\n\n".
						'<!-- Put site-specific property overrides in this file. -->'."\n".
						'<configuration>'."\n".
'    <property>
        <name>yarn.nodemanager.aux-services</name>
        <value>mapreduce.shuffle</value>
    </property>

    <property>
        <name>yarn.nodemanager.aux-services.mapreduce.shuffle.class</name>
        <value>org.apache.hadoop.mapred.ShuffleHandler</value>
    </property>

    <property>
        <name>yarn.resourcemanager.resource-tracker.address</name>
        <value>'.$rm_ip.':8025</value>
        <description>host is the hostname of the resource manager and port is the port on which the NodeManagers contact the Resource Manager.
        </description>
    </property>

    <property>
        <name>yarn.resourcemanager.scheduler.address</name>
        <value>'.$rm_ip.':8030</value>
        <description>host is the hostname of the resourcemanager and port is the port on which the Applications in the cluster talk to the Resource Manager.
        </description>
    </property>

    <property>
        <name>yarn.resourcemanager.scheduler.class</name>
        <value>org.apache.hadoop.yarn.server.resourcemanager.scheduler.capacity.CapacityScheduler</value>
        <description>In case you do not want to use the default scheduler</description>
    </property>

    <property>
        <name>yarn.resourcemanager.address</name>
        <value>'.$rm_ip.':8040</value>
        <description>the host is the hostname of the ResourceManager and the port is the port on which the clients can talk to the Resource Manager. </description>
    </property>

    <property>
        <name>yarn.nodemanager.local-dirs</name>
        <value>/tmp/nm/local</value>
        <description>the local directories used by the nodemanager</description>
    </property>

    <property>
        <name>yarn.nodemanager.address</name>
        <value>'.$nm_ip.':45454</value>
        <description>the nodemanagers bind to this port</description>
    </property>  

    <property>
        <name>yarn.nodemanager.resource.memory-mb</name>
        <value>4096</value>
        <description>the amount of memory on the NodeManager in GB</description>
    </property>
 
    <property>
        <name>yarn.nodemanager.remote-app-log-dir</name>
        <value>/tmp/nm/app-logs</value>
        <description>directory on hdfs where the application logs are moved to </description>
    </property>

    <property>
        <name>yarn.nodemanager.log-dirs</name>
        <value>/tmp/nm/logs</value>
        <description>the directories used by Nodemanagers as log directories</description>
    </property>
'.'</configuration>'."\n"
			);
		close YARN_XML;
	}
	else{
		die("\ncannot generate yarn-site.xml\n");
	}
}






#0.23 only
sub gen_xml_mapred_new{
	my($self,$file,$ip)=@_;
	if(open(MAPRED_XML,">".$file))
	{
		print(MAPRED_XML '<?xml version="1.0"?>'."\n".
						'<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>'."\n\n".
						'<!-- Put site-specific property overrides in this file. -->'."\n".
						'<configuration>'."\n".
						'    <property>'."\n".
						'        <name>mapreduce.framework.name</name>'."\n".
						'        <value>yarn</value>'."\n".
						'    </property>'."\n".
						'</configuration>'."\n"
			);
		close MAPRED_XML;
	}
	else{
		die("\ncannot generate mapred-site.xml\n");
	}
}






sub gen_xml_hdfs{
	my($self,$file)=@_;
	if(open(HDFS_XML,">".$file))
	{
		print(HDFS_XML '<?xml version="1.0"?>'."\n".
						'<?xml-stylesheet type="text/xsl" href="configuration.xsl"?>'."\n\n".
						'<!-- Put site-specific property overrides in this file. -->'."\n".
						'<configuration>'."\n".
						'    <property>'."\n".
						'        <name>dfs.replication</name>'."\n".
						'        <value>'.'2</value>'."\n".
						'    </property>'."\n".
						'</configuration>'."\n"
			);
		close HDFS_XML;
	}
	else {
		die("\ncannot generate hdfs-site.xml\n");
	}
}

sub deploy_new {
    my ($self, %args) = @_;
    $self -> config_network();
    $self -> yarn_config();
    $self -> generate_credential();
    $self -> start_yarn();
}



sub config_network {
    print ("Start deploying.\n");

    my ($self, %args) = @_;

    my $vc = $self->{'vc'};
    # my $host_num = $vc->get_host_num();
    my $host_num = $self->get_deployed_host_num();

    my %ip_host_mapping = ("localhost","127.0.0.1");

    # Get all nodes in cluster into the list.
    my $cfg_XML = Config_XML->new('./config.xml');

    my @cluster_names;
  
    # Resource Manager
    my $rm_name = $cfg_XML->getOpt('name_rm');    
    my $rm_list = $self->list(node_name => $rm_name);
    my $increment = 1; 

    foreach (@$rm_list) {
        my $rm_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$rm_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    # Name Node
    my $nn_name = $cfg_XML->getOpt('name_nn');
    my $nn_list = $self->list(node_name => $nn_name);
        
    foreach (@$nn_list) {
        my $nn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$nn_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    # Data Node
    my $dn_name = $cfg_XML->getOpt('name_dn');
    my $dn_list = $self->list(node_name => $dn_name);
    foreach (@$dn_list) {
        my $dn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$dn_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    # Node Manager
    my $nm_name = $cfg_XML->getOpt('name_nm');
    my $nm_list = $self->list(node_name => $nm_name);
        
    foreach (@$nm_list) {
        my $nm_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$nm_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    # Compute Node
    my $cn_name = $cfg_XML->getOpt('name_cn');
    my $cn_list = $self->list(node_name => $cn_name);
   
    foreach (@$cn_list) {
        my $cn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$cn_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    $self->gen_ip_host_map('./conf/general/hosts', %ip_host_mapping);


    # Handle network settings:

    #my @reset_pids;
    
    # Handle nodemanager first for nfs server boot up ready.
    print ("Configuring network on nodemanager.");    
    foreach (@$nm_list) {
        $self-> handle_vm_network($_, $ip_host_mapping{$self->remove_underscore($_)});
        #defined (my $pid=fork()) or die "Fork process failed! \n";
        #push (@reset_pids, $pid);
        #unless ($pid) {
            #reset_vm($_);
        #}
    }
    print ("done.\n");

    # Handle resourcemanager
    print ("Configuring network on resourcemanager.");    
    foreach (@$rm_list) {
        $self-> handle_vm_network($_, $ip_host_mapping{$self->remove_underscore($_)});
    }
    print ("done.\n");

    # Handle namenode
    print ("Configuring network on namenode.");    
    foreach (@$nn_list) {
        $self-> handle_vm_network($_, $ip_host_mapping{$self->remove_underscore($_)});
    }
    print ("done.\n");

    # Handle datanode
    print ("Configuring network on data nodes.");    
    foreach (@$dn_list) {
        $self-> handle_vm_network($_, $ip_host_mapping{$self->remove_underscore($_)});
    }
    print ("done.\n");
    sleep(20);

    # Reset all vms other than computenodes.
    $self->reset();

    my $index = 0;
    # Handle computenode
    print ("Configuring network on compute nodes.");    
    my @node_managers = @$nm_list;
    foreach (@$cn_list) {
        $self-> handle_vm_network_new($_, $ip_host_mapping{$self->remove_underscore($_)});
        my $indent = $index % $host_num;
        my $peer_nm = $node_managers[$indent];
        $self-> handle_nfs_client($_, $ip_host_mapping{$self->remove_underscore($peer_nm)});
        $index ++;
    }
    print ("done.\n");
    sleep(20); 
    $self->reset_computenodes();

    #foreach (@reset_pids) {
     #   waitpid($_, 0);
    #}



}

sub yarn_config {

    print ("Start YARN config .");

    my ($self, %args) = @_;

    my $vc = $self->{'vc'};
    #my $host_num = $vc->get_host_num();
    my $host_num = $self->get_deployed_host_num();

    my %ip_host_mapping = ("localhost","127.0.0.1");

    # Get all nodes in cluster into the list.
    my $cfg_XML = Config_XML->new('./config.xml');

    my @cluster_names;
    # Resource Manager
    my $rm_name = $cfg_XML->getOpt('name_rm');    
    my $rm_list = $self->list(node_name => $rm_name);
    my $increment = 1; 

    my $rm_hostname;
    foreach (@$rm_list) {
        $rm_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$rm_hostname} = "192.168.1.".$increment;
        $increment++; 
    }
    print ("\n");
    print ("Preparing configuration files .");
    # Name Node
    my $nn_name = $cfg_XML->getOpt('name_nn');
    my $nn_list = $self->list(node_name => $nn_name);
        
    my $nn_hostname;
    foreach (@$nn_list) {
        $nn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$nn_hostname} = "192.168.1.".$increment;
        
	$self->gen_core_site('./conf/general/core-site.xml',$nn_hostname);
        $increment++; 
    }

    # Data Node
    my $dn_name = $cfg_XML->getOpt('name_dn');
    my $dn_list = $self->list(node_name => $dn_name);
    my $hdfs_slaves="";    
    foreach (@$dn_list) {
        my $dn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$dn_hostname} = "192.168.1.".$increment;
        $hdfs_slaves = $hdfs_slaves.$dn_hostname."\n";
        $increment++; 
    } 
    $self->write_to_file('./conf/nn/slaves', $hdfs_slaves);

    # Node Manager
    my $nm_name = $cfg_XML->getOpt('name_nm');
    my $nm_list = $self->list(node_name => $nm_name);
    my $nm_hostname;
    my $mapred_slaves="";    
    foreach (@$nm_list) {
        $nm_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$nm_hostname} = "192.168.1.".$increment;
        $mapred_slaves=$mapred_slaves.$nm_hostname."\n";

        my $nm_host_path = './conf/nm/'.$nm_hostname;
        my $cmd_create_nm = "mkdir -p ".$nm_host_path;        
        `$cmd_create_nm`;
	$self->gen_yarn_site($nm_host_path.'/yarn-site.xml',$rm_hostname, $nm_hostname);
        $increment++; 
    }
    $self->write_to_file('./conf/rm/slaves', $mapred_slaves);

    # Compute Node
    my $cn_name = $cfg_XML->getOpt('name_cn');
    my $cn_list = $self->list(node_name => $cn_name);
   
    foreach (@$cn_list) {
        my $cn_hostname = $self->remove_underscore($_);
        $ip_host_mapping{$cn_hostname} = "192.168.1.".$increment;
        $increment++; 
    }

    #$self->gen_ip_host_map('./conf/general/hosts', %ip_host_mapping);
    print("done \n");
    # Above is just for generating xml files.
    ###########################################################################
    # push slaves, core-site.xml, yarn-site.xml.
    my $hadoop_path = $cfg_XML->getOpt('template_hadoop_path');

    print ("Pushing config files to resource manager .");
    foreach (@$rm_list) {
        $vc->vix_put_file_new($_, './conf/rm/slaves', $hadoop_path.'/conf/slaves');
        $vc->vix_put_file_new($_, './conf/general/core-site.xml', $hadoop_path.'/conf/core-site.xml');
        $vc->vix_put_file_new($_, './conf/nm/'.$nm_hostname.'/yarn-site.xml', $hadoop_path.'/conf/yarn-site.xml');
    }
    print("done \n");

    print ("Pushing config files to namenode .");
    foreach (@$nn_list) {
        $vc->vix_put_file_new($_, './conf/nn/slaves', $hadoop_path.'/conf/slaves');
        $vc->vix_put_file_new($_, './conf/general/core-site.xml', $hadoop_path.'/conf/core-site.xml');
        $vc->vix_put_file_new($_, './conf/nm/'.$nm_hostname.'/yarn-site.xml', $hadoop_path.'/conf/yarn-site.xml');
    }
    print("done \n");

    print ("Pushing config files to datanode .");
    foreach (@$dn_list) {
        $vc->vix_put_file_new($_, './conf/general/core-site.xml', $hadoop_path.'/conf/core-site.xml');
        $vc->vix_put_file_new($_, './conf/nm/'.$nm_hostname.'/yarn-site.xml', $hadoop_path.'/conf/yarn-site.xml');
    }
    print("done \n");

    print ("Pushing config files to nodemanager .");
    foreach (@$nm_list) {
        $vc->vix_put_file_new($_, './conf/general/core-site.xml', $hadoop_path.'/conf/core-site.xml');
        $vc->vix_put_file_new($_, './conf/nm/'.$self->remove_underscore($_).'/yarn-site.xml', $hadoop_path.'/conf/yarn-site.xml');
    }
    print("done \n");
    ###########################################################################
    # Now, doing credential.

}



sub generate_credential {
    print ("Now,Configure credentials...\n");

    my ($self, %args) = @_;

    my $vc = $self->{'vc'};
    #my $host_num = $vc->get_host_num();
    my $host_num = $self->get_deployed_host_num();

    my %ip_host_mapping = ("localhost","127.0.0.1");

    # Get all nodes in cluster into the list.
    my $cfg_XML = Config_XML->new('./config.xml');

    my @cluster_names;
    # Resource Manager
    my $rm_name = $cfg_XML->getOpt('name_rm');    
    my $rm_list = $self->list(node_name => $rm_name);
    my $increment = 1; 

    print ("Configuring credential on resource manager .");
    foreach (@$rm_list) {
        $self->cleanup_known_hosts($_);
        my $rm_hostname = $self->remove_underscore($_);
        my $current_ip = "192.168.1.".$increment;
        $ip_host_mapping{$rm_hostname} = $current_ip;
        $increment++;
        $self->get_ssh_key($_, "./conf/rm/id_rsa.pub");
 
        #ResourceManager need to put keys and known_hosts to itself.
        $self->put_authorized_key($_, "./conf/rm/id_rsa.pub");        
        $self->get_known_hosts($_, $current_ip, './conf/rm/known_hosts');
        $self->push_known_hosts($_, './conf/rm/known_hosts');

        #$vc->vmrun_new(vm_name => $_, operation_type => 'runScriptInGuest', rest_args => "/bin/bash \"source /home/hduser/.bashrc; /home/hduser/sshadd.sh;\"");
    }
    print ("done\n");

    # Name Node
    my $nn_name = $cfg_XML->getOpt('name_nn');
    my $nn_list = $self->list(node_name => $nn_name);
        
    print ("Configuring credential on name node .");
    foreach (@$nn_list) {
        $self->cleanup_known_hosts($_);
        my $nn_hostname = $self->remove_underscore($_);
        my $current_ip = "192.168.1.".$increment;
        $ip_host_mapping{$nn_hostname} = $current_ip;
        $increment++; 
        $self->get_ssh_key($_, "./conf/nn/id_rsa.pub");
 
        #namenode need to put keys and known_hosts to itself.
        $self->put_authorized_key($_, "./conf/nn/id_rsa.pub");        
        $self->get_known_hosts($_, $current_ip, './conf/nn/known_hosts');
        $self->push_known_hosts($_, './conf/nn/known_hosts');
        
    }
    print ("done\n");

    # Data Node
    my $dn_name = $cfg_XML->getOpt('name_dn');
    my $dn_list = $self->list(node_name => $dn_name);
    print ("Configuring credential on data nodes .");
    foreach (@$dn_list) {
        $self->cleanup_authorized_key($_);
        my $dn_hostname = $self->remove_underscore($_);
        my $current_ip = "192.168.1.".$increment;
        $ip_host_mapping{$dn_hostname} = $current_ip;
        $increment++;


        my $dn_host_path = './conf/dn/'.$dn_hostname;
        my $cmd_create_dn = "mkdir -p ".$dn_host_path;        
        `$cmd_create_dn`;

        $self->put_authorized_key($_, "./conf/nn/id_rsa.pub"); 
        $self->get_known_hosts($_, $current_ip, './conf/dn/'.$dn_hostname.'/known_hosts');
        my @nn_all = @$nn_list;
        $self->push_known_hosts($nn_all[0], './conf/dn/'.$dn_hostname.'/known_hosts')
    }
    print ("done\n");

    # Node Manager
    my $nm_name = $cfg_XML->getOpt('name_nm');
    my $nm_list = $self->list(node_name => $nm_name);
        
    print ("Configuring credential on node managers .");
    foreach (@$nm_list) {
        $self->cleanup_ssh($_);
        my $nm_hostname = $self->remove_underscore($_);
        my $current_ip = "192.168.1.".$increment;
        $ip_host_mapping{$nm_hostname} = $current_ip;
        $increment++; 
        $self->get_ssh_key($_, './conf/nm/'.$nm_hostname.'/id_rsa.pub'); 
        $self->put_authorized_key($_, "./conf/rm/id_rsa.pub"); 
        $self->get_known_hosts($_, $current_ip, './conf/nm/'.$nm_hostname.'/known_hosts');
        my @rm_all = @$rm_list;
        $self->push_known_hosts($rm_all[0], './conf/nm/'.$nm_hostname.'/known_hosts');
    }
    print ("done\n");

    # Compute Node
    my $cn_name = $cfg_XML->getOpt('name_cn');
    my $cn_list = $self->list(node_name => $cn_name);
   
    print ("Configuring credential on compute nodes .");
    my $index = 0;

    foreach (@$cn_list) {
        $self->cleanup_authorized_key($_);
        my $peer_index = $index % $host_num;
        my $cn_hostname = $self->remove_underscore($_);
        my $current_ip = "192.168.1.".$increment;
        $ip_host_mapping{$cn_hostname} = $current_ip;
        $increment++;
        
        my @nm_all = @$nm_list;
 
        my $cn_host_path = './conf/cn/'.$cn_hostname;
        my $cmd_create_cn = "mkdir -p ".$cn_host_path;        
        `$cmd_create_cn`;
        $self->put_authorized_key($_, './conf/nm/'.$self->remove_underscore($nm_all[$peer_index]).'/id_rsa.pub'); 
        $self->get_known_hosts($_, $current_ip, './conf/cn/'.$cn_hostname.'/known_hosts');
        $self->push_known_hosts($nm_all[$peer_index], './conf/cn/'.$cn_hostname.'/known_hosts');

        $index++;
    }
    print ("done\n");

    #$self->gen_ip_host_map('./conf/general/hosts', %ip_host_mapping);
}

sub start_yarn {
    print ("Start Yarn services.\n");

    my ($self, %args) = @_;

    my $vc = $self->{'vc'};

    # Get all nodes in cluster into the list.
    my $cfg_XML = Config_XML->new('./config.xml');

    my $hadoop_path = $cfg_XML->getOpt('template_hadoop_path');
    # Resource Manager
    my $rm_name = $cfg_XML->getOpt('name_rm');    
    my $rm_list = $self->list(node_name => $rm_name);
    my @rm_all=@$rm_list;

    # Name Node
    my $nn_name = $cfg_XML->getOpt('name_nn');    
    my $nn_list = $self->list(node_name => $nn_name);
    my @nn_all=@$nn_list;
    
    print "starting HDFS .";
    
    $vc->vmrun_new(vm_name=>$nn_all[0], operation_type => 'runScriptInGuest', rest_args => '/bin/bash "source /home/hduser/.bashrc; '.$hadoop_path.'/bin/hadoop namenode -format;'.$hadoop_path.'/sbin/start-dfs.sh;"');
    print "done.\n";

    print "starting MapReduce .";
    $vc->vmrun_new(vm_name=>$rm_all[0],operation_type=>'runScriptInGuest',rest_args=>'/bin/bash "source /home/hduser/.bashrc; '.$hadoop_path.'/bin/start-all.sh;"');
    print "done.\n";
	
    print("\nHadoop 0.23 with VM container is up now!\n\n");
    print("For HDFS info, please visit: http://".$self->remove_underscore($nn_all[0]).":50070\n");
        #0.23 only
    print("For Yarn info, please visit: http://".$self->remove_underscore($rm_all[0]).":8088\n");
    print("\n\n\n");
    print("\n\nEnjoy vHadoop!\n\n");

}

sub remove_underscore {
    my ($self, $vm_name) = @_;
    my $vm_hostname = $vm_name;
    $vm_hostname =~ tr/_//d;
    return $vm_hostname;
}

sub handle_vm_network {
    
    my ($self, $vm_name, $vm_ip) =@_;

    #print ("Debug: handle network for vm: ".$vm_name."\n");
    my $vc = $self->{'vc'};

    # handle hosts
    $vc->vix_put_file($vm_name,'./conf/general/hosts', '/etc/hosts');

    # handle hostname 
    my $tmp_dir_path = './conf/general/'.$vm_name;
    my $cmd_create_tmp = "mkdir -p ".$tmp_dir_path;        
    `$cmd_create_tmp`;
    # host name is vm name after removing "_"
    $self->write_to_file($tmp_dir_path.'/hostname', $self->remove_underscore($vm_name)."\n");
    $vc->vix_put_file($vm_name, $tmp_dir_path.'/hostname', '/etc/hostname');
    
    # handle network interface
    $self->gen_network_interfaces('./conf/tmp/interfaces', $vm_ip);
    $vc->vix_put_file($vm_name,'./conf/tmp/interfaces', '/etc/network/interfaces');

    # cleanup nic cache
    $vc->vix_delete_file($vm_name, '/etc/udev/rules.d/70-persistent-net.rules');
    #$cluster->reset_vm();
    #reset vm
}


sub handle_vm_network_new {
    
    my ($self, $vm_name, $vm_ip) =@_;

    #print ("Debug: handle network for vm: ".$vm_name."\n");
    my $vc = $self->{'vc'};

    # handle hosts
    $vc->vix_put_file($vm_name,'./conf/general/hosts', '/etc/hosts');

    # handle hostname 
    my $tmp_dir_path = './conf/general/'.$vm_name;
    my $cmd_create_tmp = "mkdir -p ".$tmp_dir_path;        
    `$cmd_create_tmp`;
    # host name is vm name after removing "_"
    $self->write_to_file($tmp_dir_path.'/hostname', $self->remove_underscore($vm_name)."\n");
    $vc->vix_put_file($vm_name, $tmp_dir_path.'/hostname', '/etc/hostname');
    
    # handle network interface
    $self->gen_network_interfaces_new('./conf/tmp/interfaces', $vm_ip);
    $vc->vix_put_file($vm_name,'./conf/tmp/interfaces', '/etc/network/interfaces');

    # cleanup nic cache
    $vc->vix_delete_file($vm_name, '/etc/udev/rules.d/70-persistent-net.rules');
    #$cluster->reset_vm();
    #reset vm
}


sub handle_nfs_client {
    my ($self, $vm_name, $node_manager_ip) =@_;
    #print ("Debug: handle_nfs_client: ".$node_manager_ip."\n");
    my $vc = $self -> {'vc'}; 
    $self ->gen_fstab('./conf/tmp/fstab', $node_manager_ip);
    $vc->vix_put_file($vm_name, './conf/tmp/fstab', '/etc/fstab');

}

sub get_ssh_key {
    my ($self, $vm_name, $file_path) = @_;

    my $vc = $self -> {'vc'}; 
    $vc->vmrun_new(vm_name => $vm_name, operation_type => 'runScriptInGuest', rest_args => "/bin/bash 'source /home/hduser/.bashrc; rm -if ~/.ssh/id_rsa* ;ssh-keygen -t rsa -P \"\" -f ~/.ssh/id_rsa'");
    if ($? != 0) {
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
    $vc->vix_get_file($vm_name, '/home/hduser/.ssh/id_rsa.pub', $file_path);
}

sub cleanup_ssh {
    my ($self, $vm_name) = @_;
    
    my $cmd = "touch /tmp/known_hosts; touch /tmp/authorized_keys";
    `$cmd`; 
    my $vc = $self -> {'vc'}; 
    $vc->vix_put_file_new($vm_name, '/tmp/authorized_keys', '/home/hduser/.ssh/authorized_keys');
    $vc->vix_put_file_new($vm_name, '/tmp/known_hosts', '/home/hduser/.ssh/known_hosts');
    if ($? != 0) {
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
}

sub cleanup_known_hosts {
    my ($self, $vm_name) = @_;
    
    my $cmd = "touch /tmp/known_hosts";
    `$cmd`; 
    my $vc = $self -> {'vc'}; 
    $vc->vix_put_file_new($vm_name, '/tmp/known_hosts', '/home/hduser/.ssh/known_hosts');
    if ($? != 0) {
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
}

sub cleanup_authorized_key {
    my ($self, $vm_name) = @_;
    
    my $cmd = "touch /tmp/authorized_keys";
    `$cmd`; 
    my $vc = $self -> {'vc'}; 
    $vc->vix_put_file_new($vm_name, '/tmp/authorized_keys', '/home/hduser/.ssh/authorized_keys');
    if ($? != 0) {
        print ("vm_name: ".$vm_name."\n");
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
}

sub push_known_hosts {
    my ($self, $vm_name, $file_path) = @_;

    my $vc = $self -> {'vc'}; 

    $vc->vix_put_file_new($vm_name, $file_path, "/home/hduser/.ssh/known_host");
    $vc->vmrun_new(vm_name => $vm_name, operation_type => 'runScriptInGuest', rest_args => "/bin/bash 'cat /home/hduser/.ssh/known_host >> /home/hduser/.ssh/known_hosts'");
}

sub get_known_hosts {
    my ($self, $vm_name, $vm_ip, $file_path) = @_;

    my $vc = $self -> {'vc'}; 
    my $tmp_rsa_key;

    my $tmp_file_path = './conf/tmp/ssh_host_rsa_key.pub';
    $vc->vix_get_file($vm_name, '/etc/ssh/ssh_host_rsa_key.pub', $tmp_file_path);

		if (open(RSA_FILE,"<",$tmp_file_path)){
   			my @tmp_key = <RSA_FILE>;
                        my @a = split (" ", $tmp_key[0]);
                        #tricky here. remove last segment
   			$tmp_rsa_key = $a[0]." ".$a[1];
   		
   			close RSA_FILE;
		}
	        
	        if (open(GENERATE_KNOWN_HOST,">",$file_path)){
   			print(GENERATE_KNOWN_HOST $vm_ip." ".$tmp_rsa_key."\n");
   			print(GENERATE_KNOWN_HOST $self->remove_underscore($vm_name)." ".$tmp_rsa_key."\n");
   			close GENERATE_KNOWN_HOST;
		}		
	
    #$vc->vmrun_new(vm_name => $vm_name, operation_type => 'runScriptInGuest', rest_args => "/bin/bash 'source /home/hduser/.bashrc; rm -if ~/.ssh/id_rsa* ;ssh-keygen -t rsa -P \"\" -f ~/.ssh/id_rsa'");
    #if ($? != 0) {
    #    die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    #}
    #$vc->vix_get_file($vm_name, '/home/hduser/.ssh/id_rsa.pub', $file_path);
}

sub put_authorized_key {
    my ($self, $vm_name, $file_path) = @_;

    my $vc = $self -> {'vc'};
    $vc->vix_put_file_new($vm_name, $file_path, "/home/hduser/.ssh/".$vm_name."_rsa.pub");

 
    $vc->vmrun_new(vm_name => $vm_name, operation_type => 'runScriptInGuest', rest_args => "/bin/bash 'cat /home/hduser/.ssh/".$vm_name."_rsa.pub >> /home/hduser/.ssh/authorized_keys'");
    if ($? != 0) {
        die "Error: When call vmrun: Maybe Wrong arguments or virutal machine not poweron";
    }
}

sub deploy {
    my ($self, %args) = @_;
	my $vm_list_ref = $self->list();
	my @vm_list = @$vm_list_ref;	
	my $vm_num = @vm_list;
	my $cfg_XML = Config_XML->new('./config.xml');
	#print("VM number == $vm_num\n");	
	if($vm_num==0)
	{
		die("\nYou have no node at all !!!\n");
	}
	my $vc = $self->{'vc'};
   
	my $vc_service_url = $cfg_XML->getOpt('url');
	$vc_service_url =~ /(.*)\/vimService/;
	my $vc_url = $1;
	#print "vc url =".$1;
	my $hostuser = $cfg_XML->getOpt('username');
	my $hostpasswd = $cfg_XML->getOpt('password');
	my $template_url = $cfg_XML->getOpt('template_url');
	my $guest_user = $cfg_XML->getOpt('template_username');
	my $guest_passwd = $cfg_XML->getOpt('template_password');
	my $hadoop_path = $cfg_XML->getOpt('template_hadoop_path');
	
	my %ip_list;
	my $cmd;
	my @output;
	foreach my $vmname (@vm_list){
		my $name = $vmname;
		print("\nGetting IP of VM $name ... ");
	
	my $ip = $vc->configure_ip($name);

		if($ip){
		   	print("$ip.\n");
		}								
		$ip_list{$vmname}=$ip;
	}
	#generate file "masters" and "slaves", suppose vm_num is greater than min node number
	print("\nGenerating file \"masters\" and \"slaves\" ...");
	if(open(MASTER,">./masters"))
	{
		print MASTER "$ip_list{$vm_list[0]}\n$ip_list{$vm_list[1]}\n";	
		close MASTER;
	}else{
		die("\ncannot generate \"masters\" file!\n");
	}
	print " ...";
	if(open(SLAVE,">./slaves"))
	{
		for(my $i = 2;$i<$vm_num;$i++){
			print SLAVE "$ip_list{$vm_list[$i]}\n";	
		}
		close SLAVE;
	}else{
		die("\ncannot generate \"slaves\" file!\n");
	}
	print" OK.\n";
	#generate xml files
	print("\nGenerating XML files ..."); 
	$self->gen_xml_site('./core-site.xml',$ip_list{$vm_list[0]});
	print" ...";
	$self->gen_xml_mapred_new('./mapred-site.xml',$ip_list{$vm_list[1]});

	$self->gen_xml_hdfs('./hdfs-site.xml');
	print" ...";	
	#copy file "masters" and "slaves" to namenode and jobtracker
	print" OK.\n";	


	#copy file "masters" and "slaves" to namenode and jobtracker				
	foreach my $vmname ($vm_list[0],$vm_list[1]){
#		my $name = $vmname;
		my $role;
		if ($vmname =~ /\.0\b/){
			$role= "Namenode";
		}
		else{
			#$role= "JobTracker";
			#0.23 only
			$role= "ResourceManager";
		}
		print("\nCopy \"masters\" and \"slaves\" files to VM $vmname ($role)... ");
		#0.23 only
		print ("... ");
		$vc->vix_put_file($vmname,'./slaves',$hadoop_path.'/conf/slaves');
                #0.23 only
		$vc->vix_put_file($vmname,'./slaves',$hadoop_path.'/etc/hadoop/slaves');
		print ("OK.\n");
	}

	#copy xml files to all nodes
	foreach my $vmname (@vm_list){
		my $role;
		if ($vmname =~ /\.0\b/){
			$role = "Namenode";
		}elsif($vmname =~ /\.1\b/){
			#0.23 only
			$role= "ResourceManager";
			#$role = "JobTracker";
		}
		else{
			$role = "Slave";
		}
		print("\nCopy XML files to VM $vmname ($role)... ");
		$vc->vix_put_file($vmname,'./core-site.xml',$hadoop_path.'/conf/core-site.xml');

		$vc->vix_put_file($vmname,'./core-site.xml',$hadoop_path.'/etc/hadoop/core-site.xml');

		print ("... ");
		#0.23 only
		$vc->vix_put_file($vmname,'./mapred-site.xml',$hadoop_path.'/conf/mapred-site.xml'); 		
		$vc->vix_put_file($vmname,'./mapred-site.xml',$hadoop_path.'/etc/hadoop/mapred-site.xml'); 
		
 		$vc->vix_put_file($vmname,'./hdfs-site.xml',$hadoop_path.'/conf/hdfs-site.xml');
		$vc->vix_put_file($vmname,'./hdfs-site.xml',$hadoop_path.'/etc/hadoop/hdfs-site.xml');
		
		#TODO iptables is deafult to be disabled.
		$vc->vmrun(vm_name=>$vmname,operation_type=>'runScriptInGuest',rest_args=>"/bin/bash \"cd /tmp;rm -rf hadoop*;service iptables stop;\"");


		#0.23
	        $self->gen_xml_yarn('./yarn-site.xml',$ip_list{$vmname}, $ip_list{$vm_list[1]});

		$vc->vix_put_file($vmname,'./yarn-site.xml',$hadoop_path.'/etc/hadoop/yarn-site.xml');
		$vc->vix_put_file($vmname,'./yarn-site.xml',$hadoop_path.'/conf/yarn-site.xml');
                unlink "./yarn-site.xml";
		
		print ("OK.\n");
	}	
	print("\nDeleting temp files ...");
	unlink "./masters";
	unlink "./slaves";
	unlink "./mapred-site.xml";
	unlink "./core-site.xml";
	unlink "./hdfs-site.xml";
	print(" OK.\n");
	
	print("\nGenerate hosts files for nodes ...\n");
	
	my $hosts="127.0.0.1 localhost.localdomain localhost\n";
	foreach my $vmname (@vm_list){
		print("\nRetrive hostname from VM $vmname ...\n");
		$hosts .= $vc->configure_ip($vmname)." ";
		$hosts .= $vc->vix_popen($vmname, 'hostname')."\n";
	}
	open(HOSTS,">/tmp/hosts")
		or die "Cannot create hosts file!\n";
	print HOSTS $hosts;
	print ("OK.\n\nSending hosts files to nodes ... ");
	foreach my $vmname (@vm_list){
		print("\nSend to $vmname ...\n");
		$vc->vix_put_file($vmname,"/tmp/hosts","/etc/hosts");
	}

	print("\nOK\n\nTransfer complete.\n");

	###################################################################################################################
	# Below is new added.
	
	print("Generate ssh pub key on namenode and jobtracker... ");
	my $namenode_vmx_path = $vc->get_vmx_path($vm_list[0]);
	#0.23 only
	#my $jobtracker_vmx_path = $vc->get_vmx_path($vm_list[1]);	
	my $resourcemanager_vmx_path = $vc->get_vmx_path($vm_list[1]);
	
	my $cmd_generate_ssh_nn = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' runScriptInGuest "."\'$namenode_vmx_path\' "."/bin/bash "."\'/root/geSSHConfig\'";
        `$cmd_generate_ssh_nn`;

        my $cmd_generate_ssh_jt = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' runScriptInGuest "."\'$resourcemanager_vmx_path\' "."/bin/bash "."\'/root/geSSHConfig\'";        
	`$cmd_generate_ssh_jt`;

        #create directory
        my $cmd_create_tmp = "mkdir \./tmp";        
        `$cmd_create_tmp`;

        #copy dsa pub file from namenode and resourcemanager to local;
        my $cmd_copy_dsa_nn_to_local = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromGuestToHost "."\'$namenode_vmx_path\' "."/root/.ssh/id_dsa.pub"." \./tmp/nn_dsa.pub"; 
        `$cmd_copy_dsa_nn_to_local`;

        my $cmd_copy_dsa_jt_to_local = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromGuestToHost "."\'$resourcemanager_vmx_path\' "."/root/.ssh/id_dsa.pub"." \./tmp/jt_dsa.pub";
        `$cmd_copy_dsa_jt_to_local`;


	#merge the dsa pub file from namenode and jobtracker to authorized_keys	
	my $cmd_merge_nn_dsa="cat \./tmp/nn_dsa.pub > \./tmp/authorized_keys";
	`$cmd_merge_nn_dsa`;

	my $cmd_merge_jt_dsa="cat \./tmp/jt_dsa.pub >> \./tmp/authorized_keys";
	`$cmd_merge_jt_dsa`;

	print("done.\n");
	print("Dispatch authrized_keys of master nodes to all nodes... ");

	#send merged dsa pub file back to namenode, jobtracker and datanodes as authorized_keys;
	foreach my $vmname (@vm_list){
		my $node_vmx_path = $vc->get_vmx_path($vmname);		
		# send authorized_keys to all nodes.
		my $cmd_send_dsa_keys_to_node = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromHostToGuest "."\'$node_vmx_path\' "."\./tmp/authorized_keys "."/root/.ssh/authorized_keys";
		`$cmd_send_dsa_keys_to_node`;
		
		#copy rsa known host file from all nodes;
		my $cmd_copy_rsa_node_to_local = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromGuestToHost "."\'$node_vmx_path\' "."/etc/ssh/ssh_host_rsa_key.pub"." \./tmp/rsa_key.pub";
	        `$cmd_copy_rsa_node_to_local`;
	        
	        #merge at once;
	        my $des_file = './tmp/known_hosts';
	        my $tmp_rsa_file = './tmp/rsa_key.pub';
	        my $tmp_rsa_key;

	        # Read content from all configuration files
		if (open(RSA_FILE,"<",$tmp_rsa_file)){
   			my @tmp_key = <RSA_FILE>;
   			$tmp_rsa_key = $tmp_key[0];
   		
   			close RSA_FILE;
		}
	        
	        if (open(GENERATE_KNOWN_HOST,">>",$des_file)){
   			print(GENERATE_KNOWN_HOST $vc->configure_ip($vmname)." ".$tmp_rsa_key."\n");
                        my $tmp_hostname = $vc->vix_popen($vmname, 'hostname');
                        chomp($tmp_hostname);
			#print ("\'".$tmp_hostname."\'");
   			#print(GENERATE_KNOWN_HOST $vc->vix_popen($vmname, 'hostname')." ".$tmp_rsa_key."\n");
   			print(GENERATE_KNOWN_HOST $tmp_hostname." ".$tmp_rsa_key."\n");
   			close GENERATE_KNOWN_HOST;
		}		
	}
	print("done.\n");
	print("Dispatch known_hosts rsa keys to all nodes... ");
	
	foreach my $vmname (@vm_list){
		my $node_vmx_path = $vc->get_vmx_path($vmname);		
		# send known_hosts to all nodes. 
		my $cmd_send_known_hosts_to_node = "vmrun -T vc -h \'".$vc_url."\' -u \'".$hostuser."\' -p \'".$hostpasswd. "\' -gu \'".$guest_user."\' -gp \'".$guest_passwd."\' copyFileFromHostToGuest "."\'$node_vmx_path\' "."\./tmp/known_hosts "."/root/.ssh/known_hosts";
		`$cmd_send_known_hosts_to_node`;
	}
	print("done.\n");

	#my $cmd_remove_directory = "rm -rf \./tmp";
	#`$cmd_remove_directory`;				
	
	######################
	##  Rack-awareness  ##
        ######################

	print("vHadoop cluster is successfully deployed, starting the hadoop service ...\n");
	#0.23 only
	print "starting namenode and datanodes";
	$vc->vmrun(vm_name=>$vm_list[0],operation_type=>'runScriptInGuest',rest_args=>"/bin/bash \"source /root/.bashrc; $hadoop_path/bin/hadoop namenode -format;$hadoop_path/sbin/hadoop-daemon.sh start namenode; $hadoop_path/sbin/hadoop-daemon.sh start datanode;\"");

	print " ...\n";
	#0.23 only

        print "starting resourcemanager ";
        $vc->vmrun(vm_name=>$vm_list[1],operation_type=>'runScriptInGuest',rest_args=>"/bin/bash \"source /root/.bashrc; $hadoop_path/bin/yarn-daemon.sh start resourcemanager; $hadoop_path/sbin/hadoop-daemon.sh start datanode;\"");
        print "...\n";
	
	# Hard code now, need to figure out later.
	print "starting yarn nodemanager";
        my $nm_address_1 = $vc->configure_ip($vm_list[2]);
	$vc->vmrun(vm_name=>$vm_list[2],operation_type=>'runScriptInGuest',rest_args=>"/bin/bash \"source /root/.bashrc; $hadoop_path/bin/yarn-daemon.sh start nodemanager --config $hadoop_path/conf --host $nm_address_1;\"");	
	
        my $nm_address_2 = $vc->configure_ip($vm_list[3]);
	$vc->vmrun(vm_name=>$vm_list[3],operation_type=>'runScriptInGuest',rest_args=>"/bin/bash \"source /root/.bashrc; $hadoop_path/bin/yarn-daemon.sh start nodemanager --config $hadoop_path/conf --host $nm_address_2;\"");
	
	print(" \nOK.\nHadoop service is up now!\n\n");
        print("For HDFS info, please visit: http://".$vc->configure_ip($vm_list[0]).":50070\n");
        #0.23 only
        #print("For JobTracker info, please visit: http://".$vc->configure_ip($vm_list[1]).":50030\n");
        print("For MapReduce info, please visit: http://".$vc->configure_ip($vm_list[1]).":8088\n");
        print("\n\n\n");
        print("\n\nEnjoy vHadoop 0.23!\n\n");

	#Cleanup temp files.
	my $cmd_remove_directory = "rm -rf \./tmp";
	`$cmd_remove_directory`;
}

1;
################################################################
package Config_XML;

sub new {
    my ($class, $args) = @_;
    my $self = {};    
    bless $self, $class;
    $self->{'XML_file'} = $args;
	
    my $parser = XML::LibXML->new();
    $self->{'doc'} = $parser->parse_file($args);

    return $self;
}
sub getOpt{
	my ($self,$optName) = @_;
	my $rev;
	SWITCH:{
		$optName =~ /^url$/ && do{$rev = ($self->{'doc'}->find("/cluster/port"));last SWITCH;};
		$optName =~ /^username$/ && do{$rev = ($self->{'doc'}->find("/cluster/userName"));last SWITCH;};
		$optName =~ /^password$/ && do{$rev = ($self->{'doc'}->find("/cluster/password"));last SWITCH;};
		$optName =~ /template_url/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='masterNode']/url"));last SWITCH;};
		$optName =~ /^template_username$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='masterNode']/guestUserName"));last SWITCH;};
		$optName =~ /^template_password$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='masterNode']/guestPassword"));last SWITCH;};
		$optName =~ /^template_hadoop_path$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='masterNode']/hadoop_path"));last SWITCH;};
		$optName =~ /^data_center$/ && do{$rev = ($self->{'doc'}->find("/cluster/dataCenter"));last SWITCH;};
		$optName =~ /^name_template$/ && do{$rev = ($self->{'doc'}->find("/cluster/name_template"));last SWITCH;};
		

		$optName =~ /template_dd_url/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='yarnNode']/url"));last SWITCH;};
		$optName =~ /^template_dd_hadoop_path$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='yarnNode']/hadoop_path"));last SWITCH;};

		$optName =~ /^template_dd_username$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='yarnNode']/guestUserName"));last SWITCH;};
		$optName =~ /^template_dd_password$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='yarnNode']/guestPassword"));last SWITCH;};
		$optName =~ /template_nm_url/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='nodeManager']/url"));last SWITCH;};
		$optName =~ /^template_nm_hadoop_path$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='nodeManager']/hadoop_path"));last SWITCH;};


		$optName =~ /template_cn_url/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='computeNode']/url"));last SWITCH;};
		$optName =~ /^template_cn_hadoop_path$/ && do{$rev = ($self->{'doc'}->find("/cluster/templates/template[name='computeNode']/hadoop_path"));last SWITCH;};

		$optName =~ /^name_rm$/ && do{$rev = ($self->{'doc'}->find("/cluster/roles/role[name='ResourceManager']/name_format"));last SWITCH;};
		$optName =~ /^name_nn$/ && do{$rev = ($self->{'doc'}->find("/cluster/roles/role[name='NameNode']/name_format"));last SWITCH;};
		$optName =~ /^name_dn$/ && do{$rev = ($self->{'doc'}->find("/cluster/roles/role[name='DataNode']/name_format"));last SWITCH;};
		$optName =~ /^name_nm$/ && do{$rev = ($self->{'doc'}->find("/cluster/roles/role[name='NodeManager']/name_format"));last SWITCH;};
		$optName =~ /^name_cn$/ && do{$rev = ($self->{'doc'}->find("/cluster/roles/role[name='ComputeNode']/name_format"));last SWITCH;};

		$optName =~ /^name_template$/ && do{$rev = ($self->{'doc'}->find("/cluster/name_template"));last SWITCH;};

	DEFAULT:$rev=undef;
	}
	$rev;

}

1;
##################################################################################

package Common_Utility;

sub map_format {
    my $hash = shift;
    my $str = "";
    my $k;
    my $v;
    while ( ($k,$v) = each %$hash ) {
        $str .= "$k => $v\n";
    }
    return $str;
}

sub list_format {
    my $list = shift;
    my $str = "";
    foreach my $item (@$list) {
        $str .= "$item\n"
    }
    return $str;
}

sub list_sub {
    my ($a, $b) = @_;
    my @c;
    foreach my $i (@$a){
        if (grep {$_ eq $i} @$b){
	    next;
        }
        push (@c,  $i);
    }
    return \@c;
}

1;
##################################################################################

__END__
