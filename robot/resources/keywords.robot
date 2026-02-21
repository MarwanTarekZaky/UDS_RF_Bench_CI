
*** Settings ***
Library           Process

*** Variables ***
${UDS_CLI}        uds-cli

*** Keywords ***
Session Should Succeed
    [Arguments]    ${cli}    ${sess}
    ${res}=    Run Process    ${cli}    mock    session    ${sess}    stdout=PIPE    stderr=PIPE
    Should Be Equal As Integers    ${res.rc}    0

Read VIN Should Contain
    [Arguments]    ${cli}    ${did}    ${substr}
    ${res}=    Run Process    ${cli}    mock    rdbi    ${did}    stdout=PIPE    stderr=PIPE
    Should Be Equal As Integers    ${res.rc}    0
    Should Contain    ${res.stdout}    ${substr}

Download Should Succeed
    [Arguments]    ${cli}    ${file}
    ${res}=    Run Process    ${cli}    mock    download    ${file}    stdout=PIPE    stderr=PIPE
    Should Be Equal As Integers    ${res.rc}    0
