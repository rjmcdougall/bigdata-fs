#!/bin/bash
##############
# Commits changes made in a branch to the master,  master can be reset back by doing git reset --hard origin
##############
Usage()
{
   echo ""
   echo "Commits changes made in a branch to the master,  master can be reset back by doing git reset --hard origin"
   echo ""
   echo "Usage:"
   echo " $0 [-f] [-h] [-m] [master_branch]"
   echo ""
   echo " -f               # Force gcommit even when current branch is dirty"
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
      git checkout $master_branch
      git merge $current_branch
   else
      echo "Aborted: current branch is dirty commit/revert changes to current branch: $current_branch"
   fi
else
   echo "Can not run this command when in $master_branch branch"
fi
