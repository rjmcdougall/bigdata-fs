#!/usr/bin/perl

my $filename = $ARGV[0];
die "Usage: $0 <filename>\n"                     unless $filename;
die "$0: $filename: No such file or directory\n" unless -e $filename;
die "$0: $filename: Permission denied\n"         unless -r $filename;

open(LOG, $filename);

@trace_lines=<LOG>;

$starttime = 0;

foreach my $line (@trace_lines) {
#        print "<$line>\n";
        $action = $line;
        $action =~ s/^([A-z0-9]+).*\n/\1/;
        printf ("%15s ", $action);
        $time = $line;
        if ($time =~ m/TIME/) {
                $time =~ s/.*TIME="([[0-9]+)".*\n/\1/;
                if ($starttime == 0) {
                  $starttime = $time;
                }
                printf("%8.3f ", ($time - $starttime) / 1000.0);
        } else {
                printf("         ");
        }

#        next if (! ($syscall =~ s/[0-9]+[ ]+([_a-z]+[0-9]*)\(.*\n/\1/));
        $jobid="";
        if ($line =~ m/JOBID/) {
                $jobid = $line;
                $jobid =~ s/.*JOBID="job_([^"]+)".*\n/\1/;
                printf("%s ", $jobid);
        }
        $taskid="";
        if ($line =~ m/TASKID/) {
                $jobid = $line;
                $jobid =~ s/.*TASKID="task_([^_]+_[^_]+)_.*\n/\1/;
                $taskid = $line;
                $taskid =~ s/.*TASKID="task_${jobid}_([^"]+)".*\n/\1/;
                printf("%s %s ", $jobid, $taskid);
        }
        $tasktype="";
        if ($line =~ m/TASK_TYPE/) {
                $tasktype = $line;
                $tasktype =~ s/.*TASK_TYPE="([^"]+)".*\n/\1/;
                printf("%s ", $tasktype);
        }
        $status="";
        if ($line =~ m/STATUS/) {
                $status = $line;
                $status =~ s/.*STATUS="([^"]+)".*\n/\1/;
                printf("%s ", $status);
        }
        if ($status =~ m/SUCCESS/) {
                if ($taskid =~ m/_/) {
                        $elapsed = $time - $taskstart{$taskid};
                        printf("%.3f %.3f %.3f ", ($taskstart{$taskid} - $starttime) / 1000.0, ($time - $starttime) / 1000.0, $elapsed / 1000.0);
                } else {
                        if ($jobid =~ m/_/) {
                                $elapsed = $time - $jobstart{$jobid};
                                printf("%.3f %.3f %.3f ", ($jobstart{$jobid} - $starttime) / 1000.0, ($time - $starttime) / 1000.0, $elapsed / 1000.0);
                        }
                }

        } else {
                if ($taskid && !$taskstart{$taskid}) {
                        $taskstart{$taskid} = $time;
                }
                if ($jobid && !$jobstart{$jobid}) {
                        $jobstart{$jobid} = $time;
                }
        }
        $state="";
        if ($line =~ m/STATE_STRING/) {
                $state = $line;
                $state =~ s/.*STATE_STRING="([^"]*)".*\n/\1/;
                printf("\"%s\"", $state);
        }
        printf("\n");
}


