import * as vscode from 'vscode';

const fs = require('fs');
const path = require('path');


// This method is called when your extension is activated
// Your extension is activated the very first time the command is executed
export function activate(context: vscode.ExtensionContext) {
    const palette = loadLocalJSON(context);
    createDecorationsEffects(palette);

    vscode.window.onDidChangeActiveTextEditor((editor) => {
        if (editor && isUwuFile(editor.document)) {
            updateDecorations(editor, context);
        }
    });

    vscode.workspace.onDidChangeTextDocument((event) => {
        const doc = event.document;
        if (isUwuFile(doc)) {
            const editor = vscode.window.activeTextEditor;
            if (editor) {
                updateDecorations(editor, context);
            }
        }
    });

	const disposable = vscode.commands.registerCommand('uwu-linter.decorate', () => {
        const doc = vscode.window.activeTextEditor?.document;
        if (!doc || !isUwuFile(doc)) {
            vscode.window.showInformationMessage('The active file is not a UwU file.');
            return;
        }
		const editor = vscode.window.activeTextEditor;
		if (editor) {
			updateDecorations(editor, context);
		}
	});
	context.subscriptions.push(disposable);
}

function isUwuFile(document: vscode.TextDocument): boolean {
    return document.languageId === "uwu" && document.fileName.endsWith('.uwu');
}

function loadLocalJSON(context: vscode.ExtensionContext): any {
    const filePath = path.join(context.extensionPath, 'config', 'palette.json');

    const raw = fs.readFileSync(filePath, 'utf8');
    return JSON.parse(raw);
}


let keywordDecoration:   vscode.TextEditorDecorationType;
let commentDecoration:   vscode.TextEditorDecorationType;
let functionsDecoration: vscode.TextEditorDecorationType;
let variablesDecoration: vscode.TextEditorDecorationType;
let typeDecoration:      vscode.TextEditorDecorationType;
let tiltDecoration:      vscode.TextEditorDecorationType;
let stringDecoration:    vscode.TextEditorDecorationType;
let operatorsDecoration: vscode.TextEditorDecorationType;
let numberDecoration:    vscode.TextEditorDecorationType;
let otherSymbolsDecoration: vscode.TextEditorDecorationType;


function createDecorationsEffects(palette: any) {
    keywordDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.keyword });
    commentDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.comment });
    variablesDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.variables });
    typeDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.type });
    functionsDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.functions });
    tiltDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.tilt });
    stringDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.string });
    operatorsDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.operators });
    numberDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.number });
    otherSymbolsDecoration = vscode.window.createTextEditorDecorationType({ color: palette.colors.other_symbols });
}

function updateDecorations(editor : vscode.TextEditor, context: vscode.ExtensionContext) {

    const code = editor.document.getText();
    let tokens;

    try{
        tokens = tokenize(code);
    } catch (error) {
        console.error('Error during tokenization:', error);
        return;
    }

    const keywordRanges: vscode.DecorationOptions[] = [];
    const stringRanges: vscode.DecorationOptions[] = [];
    const functionsRanges: vscode.DecorationOptions[] = [];
    const variablesRanges: vscode.DecorationOptions[] = [];
    const typeRanges: vscode.DecorationOptions[] = [];
    const tiltRanges: vscode.DecorationOptions[] = [];
    const commentRanges: vscode.DecorationOptions[] = [];
    const operatorsRanges: vscode.DecorationOptions[] = [];
    const numberRanges: vscode.DecorationOptions[] = [];
    const otherSymbolsRanges: vscode.DecorationOptions[] = [];

    tokens.forEach(token => {
        const startPos = editor.document.positionAt(token.start);
        const endPos = editor.document.positionAt(token.end);
        const range = { range: new vscode.Range(startPos, endPos) };

        if (token.type === 'keyword') keywordRanges.push(range);
        else if (token.type === 'string') stringRanges.push(range);
        else if (token.type === 'functions') functionsRanges.push(range);
        else if (token.type === 'variable') variablesRanges.push(range);
        else if (token.type === 'type') typeRanges.push(range);
        else if (token.type === 'tilt') tiltRanges.push(range);
        else if (token.type === 'comment') commentRanges.push(range);
        else if (token.type === 'operators') operatorsRanges.push(range);
        else if (token.type === 'number') numberRanges.push(range);
        else if (token.type === 'other_symbols') otherSymbolsRanges.push(range);
    });

    editor.setDecorations(commentDecoration, commentRanges);
    editor.setDecorations(keywordDecoration, keywordRanges);
    editor.setDecorations(functionsDecoration, functionsRanges);
    editor.setDecorations(stringDecoration, stringRanges);
    editor.setDecorations(typeDecoration, typeRanges);
    editor.setDecorations(tiltDecoration, tiltRanges);
    editor.setDecorations(operatorsDecoration, operatorsRanges);
    editor.setDecorations(variablesDecoration, variablesRanges);
    editor.setDecorations(numberDecoration, numberRanges);
    editor.setDecorations(otherSymbolsDecoration, otherSymbolsRanges);
}

function tokenize(code : string) {
    const tokens = [];

    const commentRegex = /<\.<[\s\S]*?>\.>|>\.<[^\n]*/g;
    const stringRegex = /(".*?"|'.*?')/g;
    const variableRegex = /\b(?:int|float|string|bool|nothing|list|dict|char|loop|pointew|each)\s+([a-zA-Z_][a-zA-Z0-9_]*)\b/g;
    const listVariableRegex = /\b(?:list\s*\[(?:int|float|string|bool|nothing|char|loop|pointew)\s*\])\s*(?!each\b)([a-zA-Z_][a-zA-Z0-9_]*)/g;
    const functionRegex = /\bfun\s+([a-zA-Z_][a-zA-Z0-9_]*)\s*/g;

    const regexList = {
        keyword: /\b(bring|fun|nofun|loop|noloop|if|noif|elif|else|from|to|each|in)\b|(->)/,
        type: /\b(int|float|string|bool|nothing|list|dict|char|pointew)\b/,
        tilt: /~/,
        operators: /(\+|\-(?!>)|\*|\/|==|&&|=|!=|%|<=|>=|<|(?<!-)>)/,
        other_symbols: /(\(|,|\)|\[|\])/,
        functions: /\b(show|push|mawwoc|fwee|memwead|memwwrite|len|memsizew)\b/,
        number: /\b(\d+)\b/,
    }

    let match;
    while ((match = commentRegex.exec(code)) !== null) {
        tokens.push({ type: "comment", start: match.index, end: match.index + match[0].length });
    }
    while ((match = stringRegex.exec(code)) !== null) {
        tokens.push({ type: "string", start: match.index, end: match.index + match[0].length });
    }

    const isInCommentOrString = Array(code.length).fill(false);
    for (const t of tokens) {
        for (let i = t.start; i < t.end; i++) isInCommentOrString[i] = true;
    }

    for (const [type, regex] of Object.entries(regexList)) {
        const globalRegex = new RegExp(regex.source, 'g');
        while ((match = globalRegex.exec(code)) !== null) {
            let blocked = false;
            for (let i = match.index; i < match.index + match[0].length; i++) {
                if (isInCommentOrString[i]) { blocked = true; break; }
            }
            if (!blocked) {
                tokens.push({ type, start: match.index, end: match.index + match[0].length });
            }
        }
    }

    let variablesNames = new Set<string>();
    while ((match = variableRegex.exec(code)) !== null) {
        let blocked = false;
        for (let i = match.index; i < match.index + match[0].length; i++) {
            if (isInCommentOrString[i]) { blocked = true; break; }
        }
        if (!blocked) {
            variablesNames.add(match[1]);
        }
    }
    while ((match = listVariableRegex.exec(code)) !== null) {
        let blocked = false;
        for (let i = match.index; i < match.index + match[0].length; i++) {
            if (isInCommentOrString[i]) { blocked = true; break; }
        }
        if (!blocked) {
            variablesNames.add(match[1]);
        }
    }
    for (const varName of variablesNames) {
        const varRegex = new RegExp(`\\b${varName}\\b`, 'g');
        while ((match = varRegex.exec(code)) !== null) {
            let blocked = false;
            for (let i = match.index; i < match.index + match[0].length; i++) {
                if (isInCommentOrString[i]) { blocked = true; break; }
            }
            if (!blocked) {
                tokens.push({ type: "variable", start: match.index, end: match.index + match[0].length });
            }
        }
    }

    let functionNames = new Set<string>();
    while ((match = functionRegex.exec(code)) !== null) {
        let blocked = false;
        for (let i = match.index; i < match.index + match[0].length; i++) {
            if (isInCommentOrString[i]) { blocked = true; break; }
        }
        if (!blocked) {
            functionNames.add(match[1]);
        }
    }
    for (const funcName of functionNames) {
        const funcRegex = new RegExp(`\\b${funcName}\\b`, 'g');
        while ((match = funcRegex.exec(code)) !== null) {
            let blocked = false;
            for (let i = match.index; i < match.index + match[0].length; i++) {
                if (isInCommentOrString[i]) { blocked = true; break; }
            }
            if (!blocked) {
                tokens.push({ type: "functions", start: match.index, end: match.index + match[0].length });
            }
        }
    }
    return tokens;
}


// This method is called when your extension is deactivated
export function deactivate() {}
