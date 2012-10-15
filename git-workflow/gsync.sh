#!/bin/bash
##############
# Syncs current branch with the changes from master, refuses to sync if there are any uncommited changes
##############

Usage()
{
   echo ""
   echo "Syncs current branch with the changes from master (or optional master branch name), refuses to sync if there are any uncommited changes"
   echo ""
   echo "Usage:"
   echo " $0 [-f] [-h] -[m] [master_branch]"
   echo ""
   echo " -f               # Force gsync even when current branch is dirty"
   echo " -h               # Print this help message"
   echo " -m [master]      # Optional master branch to use, default is [master]"
   echo ""   
}
master_branch=branch-0.23.0
while [ "$#" -gt "0" ]
do
   case $1 in
      -f)
         force="true"
         ;;
      -h)
         Usage
         exit 0
         ;;
      -m)
         shift
         master_branch=$1         
         ;;
       *)         
         Usage
         exit 0
         ;;
    esac
    shift
done


current_branch=`git branch --no-color 2> /dev/null | sed -e '/^[^*]/d' -e 's/* \(.*\)/\1/'`
if [ "$current_branch" != "$master_branch" ]
then
   if [[ $force || $(git status 2> /dev/null | tail -n1) = "nothing to commit (working directory clean)" ]]
   then
      git checkout $master_branch
      git pull
      git checkout $current_branch
      git rebase $master_branch
   else
      echo "Aborted: current branch is dirty commit/revert changes to current branch: $current_branch"
   fi
else
   echo "Aborted: Can not gsync $master_branch"
fi