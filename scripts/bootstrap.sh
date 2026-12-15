#!/usr/bin/bash
#------------------------------------------------------------------------------

pushd $(dirname $0)/.. >/dev/null
root=${PWD}
popd >/dev/null

echo ${root}

. ${root}/scripts/import_env.sh

#------------------------------------------------------------------------------

defines="-DINSTALL_DIRECTORY=${INSTALL_DIRECTORY}"

#------------------------------------------------------------------------------

mkdir -p ${root}/debug

pushd ${root}/debug >/dev/null
cmake -DCMAKE_BUILD_TYPE=Debug "-DINSTALL_DIRECTORY=${root}" ..
popd >/dev/null

#------------------------------------------------------------------------------

mkdir -p ${root}/release

pushd ${root}/release >/dev/null
cmake -DCMAKE_BUILD_TYPE=Release "-DINSTALL_DIRECTORY=${INSTALL_DIRECTORY}" ..
popd >/dev/null

#------------------------------------------------------------------------------

mkdir -p ${root}/coverage

pushd ${root}/coverage >/dev/null
cmake -DCMAKE_BUILD_TYPE=Coverage "-DINSTALL_DIRECTORY=${root}" ..
popd >/dev/null

#------------------------------------------------------------------------------
