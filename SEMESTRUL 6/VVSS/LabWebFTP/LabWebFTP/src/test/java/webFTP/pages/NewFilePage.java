package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;
import org.openqa.selenium.By;

public class NewFilePage extends PageObject {

    // Selectorul care a funcționat perfect la 12:18!
    @FindBy(css = "input[name='newNames[1]'], input[name^='newfilename'], input[type='text']")
    private WebElementFacade filenameInput;

    @FindBy(name = "text")
    private WebElementFacade contentTextarea;

    @FindBy(css = "a[title='Save (accesskey s)'], input[value='Save']")
    private WebElementFacade saveButton;

    @FindBy(css = "a[title='Back (accesskey b)']")
    private WebElementFacade backButton;

    public void enter_filename(String filename) {
        filenameInput.waitUntilVisible().type(filename);
    }

    public void enter_content(String content) {
        contentTextarea.type(content);
    }

    public void click_save() {
        if (saveButton.isPresent()) {
            saveButton.click();
        } else {
            find(By.cssSelector("input[type='submit'], button[type='submit']")).click();
        }
    }

    public void click_back() {
        // Punem sleep scurt pentru a ne asigura că s-a terminat salvarea înainte de a da Back
        try { Thread.sleep(1000); } catch (InterruptedException e) {}
        
        if (backButton.isPresent()) {
            backButton.waitUntilVisible().click();
        } else {
            // Fallback în caz că backButton nu e găsit
            find(By.cssSelector("a[href*='state=browse']")).click();
        }
    }
}
