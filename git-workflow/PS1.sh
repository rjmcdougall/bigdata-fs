function parse_git_dirty {
  [[ $(git status 2> /dev/null | tail -n1) != "nothing to commit (working directory clean)" ]] && echo "*"
}

function git_branch {
  git branch --no-color 2> /dev/null | sed -e '/^[^*]/d' -e "s/* \(.*\)/(\1$(parse_git_dirty))/"
}
# \newline\green\user@\host\purple\function\yellow\workingdirectory\white\newline\$
export PS1="\n\[\e[32m\]\u@\h\[\e[35m\]\$(git_branch) \[\e[33m\]\w\[\e[0m\]\n\$ "