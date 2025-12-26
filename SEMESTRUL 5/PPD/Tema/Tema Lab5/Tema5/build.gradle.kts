
plugins {
    java
    application
}

group = "ro.ppd2025"
version = "1.0-SNAPSHOT"

repositories {
    mavenCentral()
}

dependencies {
    testImplementation(platform("org.junit:junit-bom:5.10.0"))
    testImplementation("org.junit.jupiter:junit-jupiter")
    implementation("org.xerial:sqlite-jdbc:3.45.2.0")

}

tasks.test {
    useJUnitPlatform()
}

application {
    mainClass.set("ro.ppd2025.Main")
}
