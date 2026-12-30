#!/usr/bin/env bash

# set args
cmd=$1
shift

# disable terminal buffering for instant key response
stty raw -echo
java -XX:+UseParallelGC -jar ${cmd}.jar $*
# restore normal terminal
stty cooked echo
