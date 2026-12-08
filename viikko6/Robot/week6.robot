*** Settings ***
Library   String
Library   SerialLibrary

*** Variables ***
${com}      COM5
${baud}     115200
${board}    nRF

# Virhekoodit, samat kuin TimeParser.h / main.c
${TIME_LEN_ERROR}         -1
${TIME_VALUE_ERROR}       -3
${TIME_NEGATIVE_ERROR}    -4
${TIME_CHAR_ERROR}        -5
${TIME_ZERO_ERROR}        -6

*** Test Cases ***
Connect Serial
    Log To Console    Connecting to ${board}
    Add Port    ${com}    baudrate=${baud}    encoding=ascii    timeout=5
    Port Should Be Open    ${com}
    # Tyhjennetään laitteen puskuri mahdollisesta roskasta (esim. käsin kirjoitetut merkit)
    Write Data    \n    encoding=ascii
    Sleep    0.5s
    Reset Input Buffer
    Reset Output Buffer

# Oikeat aikamerkkijonot
Serial HHMMSS Correct Time
    Send Time And Check    000120    80

Serial HHMMSS Correct Time Short
    Send Time And Check    000005    5

Serial HHMMSS Seconds Max
    Send Time And Check    000059    59

# Virheelliset aikamerkkijonot
Serial HHMMSS Seconds Over Max
    Send Time And Check    001067    ${TIME_VALUE_ERROR}

Serial HHMMSS Minutes Over Max
    Send Time And Check    006000    ${TIME_VALUE_ERROR}

Serial HHMMSS Hours Over Max
    Send Time And Check    240001    ${TIME_VALUE_ERROR}

Serial HHMMSS Negative
    Send Time And Check    00-101    ${TIME_NEGATIVE_ERROR}

Disconnect Serial
    Log To Console    Disconnecting ${board}
    [TearDown]    Delete Port    ${com}

*** Keywords ***
Send Time And Check
    [Arguments]    ${time}    ${expected}
    Reset Input Buffer
    # Merkki kerrallaan pienellä viiveellä, ettei laitteen UART hukkaa merkkejä
    @{chars} =    Split String To Characters    ${time}
    FOR    ${c}    IN    @{chars}
        Write Data    ${c}    encoding=ascii
        Sleep    20ms
    END
    Write Data    \n    encoding=ascii
    Log To Console    Send time ${time}
    ${read} =    Read Until    encoding=ascii
    ${read} =    Strip String    ${read}
    Log To Console    Received ${read}
    Should Be Equal As Strings    ${read}    ${expected}
    Log To Console    Tested ${read} is same as ${expected}
