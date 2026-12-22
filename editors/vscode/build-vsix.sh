#!/bin/sh
# Build tkforge-<version>.vsix without vsce: a .vsix is a zip with
# [Content_Types].xml, extension.vsixmanifest and extension/ payload.
set -eu
cd "$(dirname "$0")"
VERSION=$(python3 -c "import json;print(json.load(open('package.json'))['version'])")
OUT="tkforge-$VERSION.vsix"
STAGE=$(mktemp -d)
mkdir -p "$STAGE/extension/syntaxes" "$STAGE/extension/snippets"
cp package.json extension.js language-configuration.json README.md "$STAGE/extension/"
cp syntaxes/tk.tmLanguage.json "$STAGE/extension/syntaxes/"
cp snippets/tk.json "$STAGE/extension/snippets/"
cat > "$STAGE/[Content_Types].xml" <<'XML'
<?xml version="1.0" encoding="utf-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="json" ContentType="application/json"/><Default Extension="js" ContentType="application/javascript"/><Default Extension="md" ContentType="text/markdown"/><Default Extension="vsixmanifest" ContentType="text/xml"/></Types>
XML
cat > "$STAGE/extension.vsixmanifest" <<XML
<?xml version="1.0" encoding="utf-8"?>
<PackageManifest Version="2.0.0" xmlns="http://schemas.microsoft.com/developer/vsx-schema/2011">
  <Metadata>
    <Identity Language="en-US" Id="tkforge" Version="$VERSION" Publisher="elvasi"/>
    <DisplayName>TkForge</DisplayName>
    <Description>Tk syntax, snippets, run/build and tk check diagnostics</Description>
    <Categories>Programming Languages</Categories>
  </Metadata>
  <Installation><InstallationTarget Id="Microsoft.VisualStudio.Code"/></Installation>
  <Dependencies/>
  <Assets><Asset Type="Microsoft.VisualStudio.Code.Manifest" Path="extension/package.json" Addressable="true"/></Assets>
</PackageManifest>
XML
rm -f "$OUT"
(cd "$STAGE" && zip -qr "$OLDPWD/$OUT" '[Content_Types].xml' extension.vsixmanifest extension)
rm -rf "$STAGE"
echo "built $OUT"
