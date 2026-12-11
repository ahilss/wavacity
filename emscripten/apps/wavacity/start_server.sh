readonly SCRIPT_DIR=$(cd "$(dirname "$BASH_SOURCE")" ; pwd)
TOOLS_ROOT="${SCRIPT_DIR}/../../tools"
${TOOLS_ROOT}/httpd.py -p 5109
