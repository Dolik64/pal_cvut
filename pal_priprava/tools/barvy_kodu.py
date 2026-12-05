"""Zvyrazneni pri sestaveni HTML; cteni nevyzaduje knihovnu ani internet."""
import html
import re

from pygments.lexers import get_lexer_by_name
from pygments.token import Comment, Keyword, Name, Number, String, Text, Operator


CSS = '''
/* Barvy inspirovane tmavym motivem editoru; zdrojovy text zustava stejny. */
pre.syntax-code{background:#1e1e1e;color:#d4d4d4;tab-size:4;scroll-margin-top:100px}
.syntax-code .syn-comment{color:#8eaf78}
.syntax-code .syn-keyword{color:#569cd6}
.syntax-code .syn-control,.syntax-code .syn-preproc{color:#c586c0}
.syntax-code .syn-type{color:#4ec9b0}
.syntax-code .syn-function{color:#dcdcaa}
.syntax-code .syn-name{color:#9cdcfe}
.syntax-code .syn-string{color:#ce9178}
.syntax-code .syn-number{color:#b5cea8}
@media print{pre.syntax-code{background:#eee;color:#111}.syntax-code span{color:inherit!important}}
'''


def color_blocks(body):
    def replace(match):
        language, escaped = match.groups()
        # Vstupy, vystupy a bezny text nejsou programovaci jazyk.
        if language not in {'cpp', 'c++', 'c', 'bash', 'sh', 'python'}:
            return match.group(0)
        source = html.unescape(escaped)
        parts, recovered = [], []
        for _, token, value in get_lexer_by_name(language).get_tokens_unprocessed(source):
            recovered.append(value)
            kind = None
            if token in Comment.Preproc:
                kind = 'preproc'
            elif token in Comment:
                kind = 'comment'
            elif token in Keyword.Type or token in Name.Class or token in Name.Namespace:
                kind = 'type'
            elif token in Keyword:
                kind = 'control' if value in {'if', 'else', 'for', 'while', 'do', 'switch', 'case', 'default', 'return', 'break', 'continue', 'try', 'catch', 'throw'} else 'keyword'
            elif token in Name.Function or token in Name.Builtin:
                kind = 'function'
            elif token in String:
                kind = 'string'
            elif token in Number:
                kind = 'number'
            elif token in Name:
                kind = 'name'
            elif language in {'bash', 'sh'}:
                # Bash lexer oznacuje i nazvy prikazu a argumenty jako Text.
                if token in Operator or value in {'<', '>', '|', '>>', '&&', '||'}:
                    kind = 'control'
                elif token == Text and value.strip():
                    kind = 'name'
            text = html.escape(value)
            parts.append(f'<span class="syn-{kind}">{text}</span>' if kind else text)
        assert ''.join(recovered) == source, 'Zvyrazneni nesmi zmenit text kodu'
        return f'<pre class="syntax-code"><code class="language-{language}">' + ''.join(parts) + '</code></pre>'
    return re.sub(r'<pre><code(?: class="language-([^"\s]+)")?>(.*?)</code></pre>', replace, body, flags=re.S)
