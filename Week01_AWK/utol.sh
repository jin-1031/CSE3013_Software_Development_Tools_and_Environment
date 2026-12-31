#!/usr/bin/env bash
set -eu
export LC_ALL=C
if (( $# > 1 )); then echo 'Usage: utol.sh [directory]' >&2; exit 2; fi
dir=${1-}
if (( $# == 0 )); then
    if [[ -t 0 ]]; then printf 'Working directory: ' >&2; fi
    IFS= read -r dir || :
fi
if [[ $dir == - ]]; then dir=./-; fi
CDPATH='' cd -- "${dir:-.}" || exit 1
[[ -r . && -w . && -x . ]] || exit 1
shopt -s nullglob dotglob
src=() dst=()
for file in *; do
    [[ -f $file && ! -L $file ]] || continue
    target=${file~~}
    [[ $file != "$target" ]] || continue
    if [[ -e $target || -L $target ]]; then
        printf 'Name conflict: %q\n' "$target" >&2
        exit 1
    fi
    src+=("$file")
    dst+=("$target")
done

# 정상 종료 전 오류나 중단이 발생하면 완료한 항목을 역순으로 복구한다.
done_count=0
rollback() {
    trap '' HUP INT TERM
    for ((i=done_count-1; i>=0; --i)); do
        if [[ ! -e ${src[i]} && ! -L ${src[i]} ]]; then
            mv -nT -- "${dst[i]}" "${src[i]}" || echo "Rollback failed" >&2
        fi
    done
}
trap rollback EXIT
trap 'exit 1' HUP INT TERM
for i in "${!src[@]}"; do
    done_count=$((i+1))
    mv -nT -- "${src[i]}" "${dst[i]}"
    [[ ! -e ${src[i]} ]]
done
trap - EXIT HUP INT TERM
