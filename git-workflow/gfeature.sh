#!/bin/bash
##############
# Start working on a new feature
# gfeature.sh branchname
#  List all the branches
# gfeature.sh 
##############
Usage()
{
   echo ""
   echo "List all the features or start work on a new feature"
   echo ""
   echo "Usage:"
   echo " $0 [-f] [-h] [-m] [master_branch] [feature]"
   echo ""
   echo " -f               # Force gfeature even when current branch is dirty"
   echo " -h               # Print this help message"
   echo " feature          # Feature name, creates or switches to that feature"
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
         feature=$1         
         ;;
    esac
    shift
done


if [ "$feature" = "" ]
   then
      git branch -a
      exit 0
fi

feature_present=`git branch -a --no-color 2>/dev/null|grep $feature`
current_branch=`git branch --no-color 2> /dev/null | sed -e '/^[^*]/d' -e 's/* \(.*\)/\1/'`
if [ "$feature_present" = "" ]   
   then
      if [[ -z $force && $(git status 2> /dev/null | tail -n1) != "nothing to commit (working directory clean)" ]]
      then
         echo "Aborted: current branch is dirty"
         exit 1
      fi
      git checkout $master_branch|grep  "is ahead" 
      if [ "$?" = 0 ]
         then      
            echo "Aborted: creating feature ${feature}"
            echo "$master_branch differs from origin push/reset these changes before creating new feature"            
            exit 1       
      fi
      git pull
      git checkout -b $feature
   else
   if [ "$current_branch" != "$feature" ]
      then
      git checkout $feature
   fi
fi