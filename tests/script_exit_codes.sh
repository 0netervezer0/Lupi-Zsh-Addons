#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
export HOME="$work" PATH="$work:$PATH"
cc main/*.c -o "$work/lupi"
printf '#!/bin/sh\nexit "${EDITOR_STATUS:-0}"\n' > "$work/nano"
chmod +x "$work/nano"

expect_status() {
    expected=$1
    shift
    actual=0
    "$work/lupi" "$@" > "$work/output" 2>&1 || actual=$?
    if [ "$actual" -ne "$expected" ]; then
        cat "$work/output" >&2
        echo "lupi $* returned $actual, expected $expected" >&2
        exit 1
    fi
}

expect_status 1 script
expect_status 1 script unknown
expect_status 1 script create
expect_status 1 script list extra
expect_status 1 script list
expect_status 1 script create missing "$work/missing.sh"
expect_status 0 script create first
expect_status 1 -s ca first
expect_status 0 -s ca second "$work/nano"
expect_status 0 -s ls
expect_status 1 script rename first second
expect_status 1 script rename first first
expect_status 0 -s rn first third
expect_status 1 script edit first
expect_status 0 -s ed third
export EDITOR_STATUS=2
expect_status 1 script edit third
expect_status 1 script create fourth
expect_status 0 -s rm third
expect_status 1 script remove third
unset HOME
expect_status 1 script list
echo "Script exit codes passed"
