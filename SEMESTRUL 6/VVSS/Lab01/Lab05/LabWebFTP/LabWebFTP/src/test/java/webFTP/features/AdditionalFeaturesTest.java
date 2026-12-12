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

    @Before
    public void setup() {
        webdriver.get("https://vvss:strugure@scs.ubbcluj.ro/vvta/net2ftp/index.php");
        loginSteps.click_saveCookies();
        loginSteps.login_steps("localhost", "vvta1", "vvta1");
    }

    @Test
    public void testCreateNewFile() {
        accountSteps.click_new_file();
        newFileSteps.create_file("test_file.txt", "Hello world");
        accountSteps.should_be_able_to_see_new_directory("test_file.txt"); // Reusing check
    }

    @Test
    public void testRenameFile() {
        // Assume test_file.txt exists or create it
        accountSteps.select_directory_to_delete("test_file.txt"); // Reusing selection
        accountSteps.click_rename();
        renameSteps.rename_to("renamed_file.txt");
        accountSteps.should_be_able_to_see_new_directory("renamed_file.txt");
    }

    @Test
    public void testSearchFile() {
        accountSteps.click_search();
        searchSteps.search_for("renamed_file.txt");
        // Verification would depend on the search results page
    }

    @Test
    public void testCopyFile() {
        accountSteps.select_directory_to_delete("renamed_file.txt");
        accountSteps.click_copy();
        copySteps.copy_to("/home/vvta1/backup");
        // Verification
    }
}
