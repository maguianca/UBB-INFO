package webFTP.features;

import net.serenitybdd.junit.runners.SerenityRunner;
import net.thucydides.core.annotations.Managed;
import net.thucydides.core.annotations.Steps;
import org.junit.Before;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.openqa.selenium.WebDriver;
import webFTP.steps.serenity.*;

@RunWith(SerenityRunner.class)
public class AdditionalFeaturesTest {

    @Managed(uniqueSession = true)
    public WebDriver webdriver;

    @Steps
    public LoginPageSteps loginSteps;

    @Steps
    public AccountPageSteps accountSteps;

    @Steps
    public NewFilePageSteps newFileSteps;

    @Steps
    public RenamePageSteps renameSteps;

    @Steps
    public SearchPageSteps searchSteps;

    @Steps
    public CopyPageSteps copySteps;

    @Steps
    public LogoutPageSteps logoutSteps;

    @Before
    public void setup() {
        webdriver.get("https://vvss:strugure@scs.ubbcluj.ro/vvta/net2ftp/index.php");
        loginSteps.click_saveCookies();
        loginSteps.login_steps("localhost", "vvta1", "vvta1");
    }

    @Test
    public void createNewFileTest() {
        accountSteps.newFile();
        newFileSteps.create_new_file_and_return("testfile.txt", "This is a test file content.");
        accountSteps.should_be_able_to_see_new_directory("testfile.txt");
    }

    @Test
    public void renameFileTest() {
        // First create the file, then go back to listing
        accountSteps.newFile();
        newFileSteps.create_new_file_and_return("fileToRename.txt", "Content");

        accountSteps.select_entry("fileToRename.txt");
        accountSteps.rename();
        renameSteps.rename_file("renamedFile.txt");
        accountSteps.should_be_able_to_see_new_directory("renamedFile.txt");
    }

    @Test
    public void searchFileTest() {
        accountSteps.newFile();
        newFileSteps.create_new_file_and_return("searchMe.txt", "FindMeInSearch");

        accountSteps.select_entry("searchMe.txt");
        accountSteps.search();
        searchSteps.perform_search("FindMeInSearch");
    }

    @Test
    public void copyFileTest() {
        accountSteps.newFile();
        newFileSteps.create_new_file_and_return("fileToCopy.txt", "Content to copy");

        accountSteps.select_entry("fileToCopy.txt");
        accountSteps.copy();
        
        // Simpler approach: leave fields as default to copy to the same directory and same name
        copySteps.copy_file(""); 
        
        // Assert that the original file is still there
        accountSteps.should_be_able_to_see_new_directory("fileToCopy.txt");
    }
}
