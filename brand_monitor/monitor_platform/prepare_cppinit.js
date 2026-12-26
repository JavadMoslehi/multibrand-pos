// Windows Script Host. Preserve quoted literals, block comments and line numbers.
function stripLineComments(source) {
    var tokens = /"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*'|\/\*[\s\S]*?\*\/|\/\/[^\r\n]*/g;
    // C translation phase 2 precedes comment recognition.
    source = source.replace(/\\(?:\r\n|\n|\r)/g, "");
    return source.replace(tokens, function (token) {
        return token.substring(0, 2) === "//" ? " " : token;
    });
}

// Only remove the last comma in an enum. Ignore strings, comments and chars.
function prepareHeader(source) {
    var text = stripLineComments(source);
    var tokens = /"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*'|\/\*[\s\S]*?\*\/|[a-zA-Z_]\w*|[^\s]/g;
    var state = 0, depth = 0, comma = -1, start = 0, result = "", m, t;
    while ((m = tokens.exec(text)) !== null) {
        t = m[0];
        if (t.substring(0, 2) === "/*") continue;
        if (depth === 0) {
            if (t === "enum") state = 1;
            else if (state && t === "{") { depth = 1; state = 0; comma = -1; }
            else if (state === 1 && /^[a-zA-Z_]/.test(t)) state = 2;
            else state = 0;
            continue;
        }
        if (t === "{") depth++;
        if (t === "}" && --depth === 0 && comma >= 0) {
            result += text.substring(start, comma) + " ";
            start = comma + 1;
        }
        comma = t === "," ? m.index : -1;
    }
    return result + text.substring(start);
}

function convert(input, output, header) {
    var fs = new ActiveXObject("Scripting.FileSystemObject");
    var stream = new ActiveXObject("ADODB.Stream");
    stream.Type = 2;
    stream.Charset = "iso-8859-1";
    stream.Open();
    stream.LoadFromFile(fs.GetAbsolutePathName(input));
    var source = stream.ReadText(-1);
    var text = header ? prepareHeader(source) : stripLineComments(source);
    stream.Close();
    stream.Open();
    stream.Charset = "iso-8859-1";
    stream.WriteText(text);
    stream.SaveToFile(fs.GetAbsolutePathName(output), 2);
    stream.Close();
}
if (typeof WScript !== "undefined") {
    convert(WScript.Arguments.Item(0), WScript.Arguments.Item(1), WScript.Arguments.length > 2);
} else {
    module.exports = stripLineComments;
    module.exports.header = prepareHeader;
}
