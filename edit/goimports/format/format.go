package format

import (
	"go/ast"
	"go/format"
	"go/token"
	"goimports/parser"
)

func Format(filename string, content []byte) []byte {
	fset := token.NewFileSet()
	file, err := parser.ParseFile(fset, filename, content, 0)
	if err != nil {
		return []byte("error:"+err.Error())
	}

	addMissingImports(file, possiblePackages(file))

	var out buffer
	if err := format.Node(&out, fset, file); err != nil {
		return []byte("error:"+err.Error())
	}
	return []byte(out)
}

type buffer []byte

func (w *buffer) Write(p []byte) (int, error) {
	*w = append(*w, p...)
	return len(p), nil
}

func possiblePackages(file *ast.File) []string {
	variables := make(map[string]bool)

	addFields := func(fields *ast.FieldList) {
		if fields == nil {
			return
		}
		for _, field := range fields.List {
			for _, name := range field.Names {
				variables[name.Name] = true
			}
		}
	}

	ast.Inspect(file, func(n ast.Node) bool {
		switch n := n.(type) {
		case *ast.FuncType:
			addFields(n.Params)
			addFields(n.Results)

		case *ast.FuncDecl:
			addFields(n.Recv)

		case *ast.GenDecl:
			if n.Tok == token.VAR {
				for _, spec := range n.Specs {
					if valueSpec, ok := spec.(*ast.ValueSpec); ok {
						for _, name := range valueSpec.Names {
							variables[name.Name] = true
						}
					}
				}
			}

		case *ast.AssignStmt:
			if n.Tok == token.DEFINE {
				for _, lhs := range n.Lhs {
					if id, ok := lhs.(*ast.Ident); ok && id.Name != "_" {
						variables[id.Name] = true
					}
				}
			}

		case *ast.RangeStmt:
			if n.Tok == token.DEFINE {
				for _, expr := range []ast.Expr{n.Key, n.Value} {
					if id, ok := expr.(*ast.Ident); ok && id.Name != "_" {
						variables[id.Name] = true
					}
				}
			}
		}
		return true
	})

	seen := make(map[string]bool)
	var candidates []string

	ast.Inspect(file, func(n ast.Node) bool {
		sel, ok := n.(*ast.SelectorExpr)
		if !ok {
			return true
		}

		base, ok := sel.X.(*ast.Ident)
		if !ok || variables[base.Name] || seen[base.Name] {
			return true
		}

		seen[base.Name] = true
		candidates = append(candidates, base.Name)
		return true
	})

	return candidates
}
func addMissingImports(file *ast.File, names []string) {
	imported := make(map[string]bool)

	for _, spec := range file.Imports {
		path := spec.Path.Value
		path = path[1 : len(path)-1]

		j := 0
		for i, c := range path {
			if c == '/' {
				j = 1 + i
			}
		}
		name := path[j:]
		if spec.Name != nil {
			name = spec.Name.Name
		}
		imported[name] = true
	}

	var specs []*ast.ImportSpec
	for _, name := range names {
		if name == "" || imported[name] {
			continue
		}

		specs = append(specs, &ast.ImportSpec{
			Name: ast.NewIdent(name),
			Path: &ast.BasicLit{
				Kind:  token.STRING,
				Value: `"missing/` + name + `"`,
			},
		})
		imported[name] = true
	}

	if len(specs) == 0 {
		return
	}

	// Append to the first import declaration, if there is one.
	for _, decl := range file.Decls {
		gen, ok := decl.(*ast.GenDecl)
		if ok && gen.Tok == token.IMPORT {
			gen.Specs = append(gen.Specs, importSpecsToNodes(specs)...)
			file.Imports = append(file.Imports, specs...)
			return
		}
	}

	// Otherwise, add a new import declaration after the package clause.
	gen := &ast.GenDecl{Tok: token.IMPORT}
	gen.Specs = importSpecsToNodes(specs)
	file.Decls = append([]ast.Decl{gen}, file.Decls...)
	file.Imports = append(file.Imports, specs...)
}

func importSpecsToNodes(specs []*ast.ImportSpec) []ast.Spec {
	nodes := make([]ast.Spec, len(specs))
	for i, spec := range specs {
		nodes[i] = spec
	}
	return nodes
}
