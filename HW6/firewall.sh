#!/bin/bash

# Check rule file
if [[ $# -ne 1 || ! -f $1 ]]; then 
    echo "rule file invalid" >&2
    exit 1
fi

rules=$(sed '/^$/d' "$1" | tr -s '\n' | tr -d ' ')
packets=$(awk -F'#' '{gsub(/ /,""); print $1}' <<< "$(cat -)")

checked=""
while IFS= read -r rule; do
    rule=$(echo "$rule" | awk -F'#' '{gsub(/ /,""); print $1}')
    [ -n "$rule" ] && checked+=$(echo "$packets" | ./firewall.exe "$rule")$'\n' # run firwall file

done <<<"$rules"

echo -e "$checked" | sort | uniq | sed '/^$/d'
