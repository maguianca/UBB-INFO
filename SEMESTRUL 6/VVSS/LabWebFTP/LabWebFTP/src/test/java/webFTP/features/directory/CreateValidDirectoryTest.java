package webFTP.features.directory;

import net.serenitybdd.junit.runners.SerenityRunner;
import net.thucydides.core.annotations.Managed;
import net.thucydides.core.annotations.Steps;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.openqa.selenium.WebDriver;
import webFTP.steps.serenity.*;

@RunWith(SerenityRunner.class)
public class CreateValidDirectoryTest {

    @Managed(uniqueSession = true)
    public WebDriver webdriver;

    @Steps
    public LoginPageSteps user;

    @Steps
    public AccountPageSteps userLoggedIn;

    @Steps
    public NewFilePageSteps newFileSteps;

    @Steps
    public RenamePageSteps renameSteps;

    @Steps
    public SearchPageSteps searchSteps;

    @Steps
    public CopyPageSteps copySteps;

    @Steps
    public LogoutPageSteps userLoggedOut;

    @Test
    public void executeEndToEndScenario() {
        // 1. Login valid
        webdriver.get("https://vvss:strugure@scs.ubbcluj.ro/vvta/net2ftp/index.php");
        user.click_saveCookies();
        user.login_steps("localhost", "vvta1", "vvta1");
        userLoggedIn.should_be_in_user_directory("/home/"+"vvta1");

        // 2. Creare fișier nou
        userLoggedIn.newFile();
        newFileSteps.create_new_file_and_return("scenariu_test.txt", "Acesta este un fisier de test pentru scenariul end-to-end.");
        userLoggedIn.should_be_able_to_see_new_directory("scenariu_test.txt");

        // 3. Redenumire fișier
        userLoggedIn.select_entry("scenariu_test.txt");
        userLoggedIn.rename();
        renameSteps.rename_file("scenariu_redenumit.txt");
        userLoggedIn.should_be_able_to_see_new_directory("scenariu_redenumit.txt");

        // 4. Copiere fișier
        userLoggedIn.select_entry("scenariu_redenumit.txt");
        userLoggedIn.copy();
        copySteps.copy_file(""); 
        userLoggedIn.should_be_able_to_see_new_directory("scenariu_redenumit.txt");

        // 5. Căutare fișier
        userLoggedIn.select_entry("scenariu_redenumit.txt");
        userLoggedIn.search();
        searchSteps.perform_search("scenariu");

        // Întoarcere înapoi la directorul principal după search pentru a putea face logout din pagina principală
        webdriver.navigate().back(); // Navigăm înapoi pentru a nu pierde sesiunea (față de un refresh pe index.php)

        // 6. Logout
        userLoggedIn.logout();
        userLoggedOut.should_see_logout_message("You have logged out from the FTP server.");
    }
} 