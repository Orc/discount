. tests/functions.sh

title "headers"

rc=0
MARKDOWN_FLAGS=

try 'single #' '#' '<p>#</p>'
try 'empty ETX' '##' '<h1>#</h1>'
try 'single-char ETX (##W)' '##W' '<h2>W</h2>'
try 'single-char ETX (##W )' '##W  ' '<h2>W</h2>'
try 'single-char ETX (## W)' '## W' '<h2>W</h2>'
try 'single-char ETX (## W )' '## W ' '<h2>W</h2>'
try 'single-char ETX (##W##)' '##W##' '<h2>W</h2>'
try 'single-char ETX (##W ##)' '##W ##' '<h2>W</h2>'
try 'single-char ETX (## W##)' '## W##' '<h2>W</h2>'
try 'single-char ETX (## W ##)' '## W ##' '<h2>W</h2>'

try 'multiple-char ETX (##Hello##)' '##Hello##' '<h2>Hello</h2>'

try 'SETEXT with trailing whitespace' \
'hello
=====  ' '<h1>hello</h1>'

summary $0

title "very long headers"

should_be() {
    if [ $count -eq $1 ]; then
	__passed=`expr $__passed + 1`
	test $VERBOSE && ./echo " ok"
    else
	__failed=`expr $__failed + 1`
	if [ "$VERBOSE" ]; then
	    ./echo " failed"
	else
	    ./echo
	    ./echo "$1"
	fi
    fi
}

eval `./markdown -VV | tr ' ' '\n' | grep MAX_ANCHOR_LENGTH`


try_header 'an anchor longer than MAX_ANCHOR_LENGTH'" ($MAX_ANCHOR_LENGTH)"

HDR=`./rep '# ' 'A' $MAX_ANCHOR_LENGTH 'B'`
count=`echo $HDR | ./markdown -ftoc | tr -Cd B | wc -c`

should_be 1

try_header 'an anchor that is not too long'

LENGTH=`expr $MAX_ANCHOR_LENGTH - 1`
HDR=`./rep '# ' 'A' $LENGTH 'B'`
count=`echo $HDR | ./markdown -ftoc | tr -Cd B | wc -c`

should_be 2

summary $0
exit $rc
