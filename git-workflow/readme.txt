Assuming you have a bash environment, windows users please use cygwin.

Preparation (all git helper scripts are present in bdc-support/scripts/git

# Put contents of PS1.sh  in your .bash_profile or .bashrc (so you can get a pretty prompt that shows your current git branch, feel free to improvise and use this)
# Put gcommit.sh, gfeature.sh and gsync.sh in your path.

Simple Workflow
{code:language=bash}
#To start work on a feature
mpollack@ubuntu(branch-0.23.0) ~/projects/hadoop-common
$ gfeature.sh feature-name

#Do work and commits, fill in the git template
mpollack@ubuntu(feature-name) ~/projects/hadoop-common
$ touch file; git add file; git commit -a -m "my file"


#To get latest changes from master (you can do this as many times as you want to sync up)
mpollack@ubuntu(feature-name) ~/projects/hadoop-common
$ gsync.sh

# Do a post-review before commiting your changes to master  (this way you can have multiple reviews at the same time)
#
# Note, for the POC we are not yet introducing a code review step at the moment, so skip this
#

#mpollack@ubuntu(feature-name) ~/projects/hadoop-common
#$ code-review 
#Review request #review-number posted.
#https://reviewboard.eng.vmware.com/r/review-number

# This can be followed by multiple local git commit to update the code for reviews, always ensure you run gsynch.sh before posting the reviews.
sjalagam@sjalagam-desk(feature-name) ~/darwin
$ echo "review change">> file;  git commit -a -ammend 
$ gsync.sh
$ post-review -r review-number


#When ready to commit your changes to master branch, follow this by git push to get your changes pushed
mpollack@ubuntu(feature-name) ~/projects/hadoop-common
$ gcommit.sh
mpollack@ubuntu(branch-0.23.0) ~/projects/hadoop-common
$ git push

#Either delete the branch feature-name or reuse it for other feautres,
mpollack@ubuntu(branch-0.23.0) ~/projects/hadoop-common
$ git branch -D feature-name
{code}

Expanded Workflow to work on multiple features
{code:language=bash}
# Start on feature1
mpollack@ubuntu(branch-0.23.0) ~/projects/hadoop-common
$ gfeature.sh feature1

#Do work and commits for feature1
mpollack@ubuntu(feature1) ~/projects/hadoop-common
$ touch file; git add file; git commit -a -m "my file"

# Start on feature2
mpollack@ubuntu(branch-0.23.0) ~/projects/hadoop-common
$ gfeature.sh feature2


#Do work and commits for feature2
mpollack@ubuntu(feature2) ~/projects/hadoop-common
$ touch file; git add file; git commit -a -m "my file"


#Switch to feature1
mpollack@ubuntu(feature2) ~/projects/hadoop-common
$ gfeature.sh feature1

#Continue changes
mpollack@ubuntu(feature1) ~/projects/hadoop-common
$ echo "blah">> file; git add file; git commit -a -m "my file"

#You can switch, post-review and commit any feature to the master
#
# Note, we do not have the code-review step for the POC
#
mpollack@ubuntu(feature1) ~/projects/hadoop-common
$ gsync.sh; post-review; gcommit.sh

#Push feature1
mpollack@ubuntu(feature1) ~/projects/hadoop-common
$ git push
{code}
