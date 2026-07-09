source .env

vsce ls-publishers | grep ${USERNAME} > /dev/null


if [ $? -ne 0 ]; then
    echo "Publisher ${USERNAME} not found. Logging in..."
    echo ${MARKETPLACE_TOKEN} | vsce login ${USERNAME}
fi

npm run compile

vsce package
vsce publish

mv *.vsix ./release/