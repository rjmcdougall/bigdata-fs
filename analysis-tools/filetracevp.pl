#!/usr/bin/perl

# linuxvm$ cp /proc/kallsyms /tmp
# linuxvm$ scp /proc/kallsyms fusion:
# fusion$ vprobe -s kallsyms path_to_vm.vmx linux64-2.6-preload.emt ubuntu-amd64-offsets.emt strace-linux-common.emt strace-linux64.emt

my %fds;
my %offsets;
my %lastoffsets;
my %logicalstart;
my %cumbytes;
my %cumlat;

sub checkoffsets
{
        $pid = $_[0];
        $fd = $_[1];
#        print "checking offset $fd, $lastoffsets{$pid, $fd} != $offsets{$pid, $fd}\n";
        if ($lastoffsets{$pid, $fd} ne $offsets{$pid, $fd}) {
                if ($cumbytes{$pid, $fd} gt 0) {
                        print "$procname,$pid,$tid,$ppid,LOGICALIO,$cumbytes{$pid, $fd},$cumbytes{$pid, $fd},$logicalstart{$pid, $fd},$cumlat{$pid, $fd},$fd,$path1,,\n";
                }
                $logicalstart{$pid, $fd} = $offsets{$pid, $fd};
                $cumbytes{$pid, $fd} = $bytes;
                $cumlat{$pid, $fd} = $lat;
        } else {
                $cumbytes{$pid, $fd} += $bytes;
                $cumlat{$pid, $fd} += $lat;
        }
        $lastoffsets{$pid, $fd} = $offsets{$pid, $fd} + $bytes;
}

my $filename = $ARGV[0];
die "Usage: $0 <filename>\n"                     unless $filename;
die "$0: $filename: No such file or directory\n" unless -e $filename;
die "$0: $filename: Permission denied\n"         unless -r $filename;

open(TRACE, $filename);

@trace_lines=<TRACE>;

print "proc,pid,tid,ppid,syscall,size,bytes,offset,lat,fd1,path1,fd2,path2\n";

foreach my $line (@trace_lines) {
#        print "<$line>\n";
        $syscall = $line;
        next if (! ($syscall =~ s/[A-z0-9\/]+[ ]+([_a-z]+[0-9]*)\(.*\n/\1/));
        $fd1 = 0;
        $fd2 = 0;
        $lat = 0;
        $size = 0;
        $offset = 0;
        $bytes = 0;
        $path1 = "";
        $path2 = "";
	$procs = $line;
	$procs =~ s/ .*//;
	($procname, $pid, $tid, $ppid) = split('/', $procs);
	$ppid = "";
#	print "syscall = <$syscall>\n";
# 14074 open("/host/hadoop/hdfs/data/current/blk_4592120221736278827_1301.meta", O_RDONLY) = 138 <0.000188>
        if ($syscall =~ m/open/) {
                $path1 = $line;
                $path1 =~ s/[A-z\/0-9]+[ ]+[a-z]+\("([^"]+)".*\n/\1/;
                $fd1 = $line;
                if ($fd1 =~ s/.* ([0-9]+) <.*>\n/\1/) {
                        $fds{$pid,$fd1} = $path1;
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        $offsets{$pid, $fd1} = 0;
                        $logicalstart{$pid, $fd1} = 0;
                        $lastoffsets{$pid, $fd1} = 0;
                        $cumbytes{$pid, $fd1} = 0;
                        $cumlat{$pid, $fd1} = 0;
                }
        }
# 11264 read(57, "UL[i4*s    902410QQQQQQQQQQRRRRR"..., 16405) = 16405  <0.000691>
        if ($syscall =~ m/read/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+),.* ([0-9]+)\) = ([0-9]+) <(.*)>\n/\1,\2,\3,\4/) {
                        ($fd1, $size, $bytes, $lat) = split(',', $params);
			if ($bytes > $size) {
				print "Erroneous read($size) = $bytes\n";
				print "=>$previousline\n";
				print "=>$line\n";
				$bytes = 0;
				next;
			}
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        checkoffsets($pid, $fd1);
                        $offsets{$pid, $fd1} += $bytes;
                }
        }
# 11261 write(87, "CCCCCCDDDDDDDD\r\nU&OiC\"P#WY   528"..., 65024) = 65024  <0.000691>
        if ($syscall =~ m/write/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+),.* ([0-9]+)\) = ([0-9]+) <(.*)>\n/\1,\2,\3,\4/) {
                        ($fd1, $size, $bytes, $lat) = split(',', $params);
			if ($bytes > $size) {
				print "Erroneous write($size) = $bytes\n";
				$bytes = 0;
				next;
			}
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        checkoffsets($pid, $fd1);
#        print "offset $fd1: $offsets{$pid, $fd1}\n";
                        $offsets{$pid, $fd1} += $bytes;
#        print "offset $fd1: $offsets{$pid, $fd1}\n";
                }
        }
# 11264 lseek(59, 0, SEEK_CUR)            = 23343616  <0.000691>
        if ($syscall =~ m/lseek/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+),.* = ([0-9]+) <(.*)>\n/\1,\2,\3/) {
                        ($fd1, $offset, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        $offsets{$pid, $fd1} = $offset;
                }
        }
# java/14774/16721/1 sendfile(80, 85, 139687390184888, 65536) = 65536 <0>
# 14077 sendfile(137, 139, [1966080], 65536) = 65536 <0.000024>
        if ($syscall =~ m/sendfile/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+), ([0-9]+), [\[]*([0-9]+)[\]]*, ([0-9]+)\) = ([0-9]+) <(.*)>\n/\1,\2,\3,\4,\5,\6/) {
                        ($fd1, $fd2, $offset, $size, $bytes, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1};
                        $path2 = $fds{$pid, $fd2};
                        print "$procname,$pid,$tid,$ppid,sendfile_to,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        print "$procname,$pid,$tid,$ppid,sendfile_from,$size,$bytes,$offset,$lat,$fd2,$path2,$fd1,$path1\n";
                        $offsets{$pid, $fd2} = $offset;
                        checkoffsets($pid, $fd1);
                        checkoffsets($pid, $fd2);
                        $offsets{$pid, $fd1} += $bytes;
                        $offsets{$pid, $fd2} += $bytes;
                }
        }
# 9880  unlink("/host/hadoop/hdfs/data/current/subdir0/blk_-3517977377232081231_1313.meta") = 0 <0.000203>
        if ($syscall =~ m/unlink/) {
                $params = $line;
                if ($params =~ s/[A-z\/0-9]+[ ]+[a-z]+\("([^"]+)".* <(.*)>\n/\1,\2/) {
                        ($path1, $lat) = split(",", $params);
                print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
        }
        }
# 16595 rename("/host/hadoop/hdfs/data/tmp/blk_-7310123057790650896_1318.meta", "/host/hadoop/hdfs/data/current/blk_-7310123057790650896_1318.meta") = 0 <0.001315>
        if ($syscall =~ m/rename/) {
                $params = $line;
                if ($params =~ s/[A-z\/0-9]+[ ]+[a-z]+\("([^"]+)", "([^"]+)".* <(.*)>\n/\1,\2,\3/) {
                        ($path1, $path2, $lat) = split(",", $params);
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }

        }
# 14090 mmap(0x7f08f4116000, 12288, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_FIXED|MAP_ANONYMOUS, -1, 0) = 0x7f08f4116000 <0.000031>
        if ($syscall =~ m/mmap/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\([x0-9a-f]+, ([0-9]+),.* ([0-9]+)\) = .* <(.*)>\n/\1,\2,\3/) {
                        ($size, $fd1, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }
# 14225 fstat(139, {st_mode=S_IFREG|0644, st_size=67108864, ...}) = 0 <0.000033>
        if ($syscall =~ m/fstat/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+),.* = .* <(.*)>\n/\1,\2/) {
                        ($fd1, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }
# 14074 stat("/host/hadoop/hdfs/data/current/blk_4592120221736278827", {st_mode=S_IFREG|0644, st_size=1719, ...}) = 0 <0.000039>
        if ($syscall =~ m/stat/) {
                $params = $line;
                if ($params =~ s/[A-z\/0-9]+[ ]+[a-z]+\("([^"]+)".* <(.*)>\n/\1,\2/) {
                        ($path1, $lat) = split(",", $params);
                print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }
# 17095 dup2(60, 81)                      = 81 <0.000292>
        if ($syscall =~ m/dup/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+[0-9]+\(([0-9]+), ([0-9]+).* = ([0-9]+) <(.*)>\n/\1,\2,\3,\4/) {
                        ($fd1, $fd2, $fd2, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1};
                        $path2 = $fds{$pid, $fd2};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        $fds{$pid, $fd1} = $fds{$pid, $fd2};
                        $offsets{$pid, $fd1} = $offsets{$pid, $fd2};
                }
        }
# 17256 close(84)                         = 0 <0.000015>
        if ($syscall =~ m/close/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+[0-9]*\(([0-9]+).*\n/\1/) {
                        $fd1 =$params;
                        $path1 = $fds{$pid, $fd1};
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                        $offsets{$pid, $fd1} = 0;
                        checkoffsets($pid, $fd1);
                }
        }
# 9881  setsockopt(57, SOL_TCP, TCP_NODELAY, [1], 4) = 0 <0.000019>
        if ($syscall =~ m/setsockopt/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+[0-9]*\(([0-9]+).* <(.*)>\n/\1,\2/) {
                        ($fd1, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1} = "socket";
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }
# java/19543/19621/4084 socket(10, 1, 0) = 73 <0>
        if ($syscall =~ m/socket/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+\(([0-9]+), ([0-9]+).* = ([0-9]+) <(.*)>\n/\1,\2,\3,\4/) {
                        ($domain, $type, $fd1, $lat) = split(',', $params);
                        $path1 = $fds{$pid, $fd1} = "socket";
                        print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }


# java/4962/4544/1 accept(62, ...) = 0
# 9881  accept(62,  <unfinished ...>
                if ($syscall =~ m/accept/) {
                $params = $line;
                if ($params =~ s/^[A-z\/0-9]+[ ]+[a-z]+[0-9]*\([0-9]+.*\) = ([0-9]+) <.*>\n/\1/) {
                $fd1 = $params;
                $path1 = $fds{$pid, $fd1} = "socket";
                print "$procname,$pid,$tid,$ppid,$syscall,$size,$bytes,$offset,$lat,$fd1,$path1,$fd2,$path2\n";
                }
        }
	$previousline = $line;
}


foreach my $fd (keys %fds)
{
#        print "closing $fd\n";
        $offsets{$fd} = 0;
        checkoffsets($fd);
}
