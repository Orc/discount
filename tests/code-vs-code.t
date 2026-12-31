. tests/functions.sh

title "inline code vs code blocks"

rc=0
MARKDOWN_FLAGS=

try -ffencedcode 'inline code that should not be treated as a code block' '`~/a` one.

## Header

`~/b` two.' \
'<p><code>~/a</code> one.</p>

<h2>Header</h2>

<p><code>~/b</code> two.</p>'

try -ffencedcode 'inline code that is treated like a code block' '```` code
code
code
````' '<pre><code class="code">code
code
</code></pre>'

try -fstrict 'inline code in strict mode' '```` code
code
code
````' '<p><code>code
code
code
</code></p>'

try -ffencedcode 'trying to finesse the clash between the spec and code blocks' '`` code
code
code
``' '<p><code>code
code
code
</code></p>'

summary $0
exit $rc
