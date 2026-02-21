
*** Settings ***
Resource    ../resources/keywords.robot

*** Variables ***
${CLI}    ${UDS_CLI}

*** Test Cases ***
Session Control Works
    Session Should Succeed    ${CLI}    0x02

Read VIN Returns MOCK
    Read VIN Should Contain    ${CLI}    0xF190    4D4F434B  # "MOCK" hex

Download Path OK
    Download Should Succeed    ${CLI}    dummy.bin
